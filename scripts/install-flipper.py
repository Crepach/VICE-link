"""Copy a built FAP over USB and compare the bytes read back from the microSD."""
import argparse
import sys
import time
from pathlib import Path

from serial.tools.list_ports import comports

root = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(root / ".tools/ufbt/current/scripts"))
from flipper.storage import FlipperStorage

target = "/ext/apps/Games/vicelink.fap"
local = root / "dist/vicelink.fap"


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--launch", action="store_true")
    parser.add_argument("--replace", action="store_true", help="Back up an earlier FAP before updating it")
    options = parser.parse_args()
    devices = [p for p in comports() if p.vid == 0x0483 and p.pid == 0x5740
               and (p.serial_number or "").lower().startswith("flip_")]
    if len(devices) != 1:
        sys.exit("Connect exactly one Flipper Zero, in normal USB mode.")
    expected = local.read_bytes()
    if not expected.startswith(b"\x7fELF"):
        sys.exit("Invalid FAP")
    with FlipperStorage(devices[0].device) as fs:
        if not fs.exist_dir("/ext/apps/Games"):
            fs.mkdir("/ext/apps/Games")
        old = fs.read_file(target) if fs.exist_file(target) else None
        if old is not None and old != expected:
            if not options.replace:
                sys.exit("Another build is installed. Close it and use --replace to update.")
            backup = root / "build" / ("previous-%d.fap" % time.time_ns())
            backup.parent.mkdir(exist_ok=True)
            backup.write_bytes(old)
            print("Previous version saved:", backup)
        if old != expected:
            fs.send_file(str(local), target)
        if fs.read_file(target) != expected:
            sys.exit("SD readback mismatch")
        print("Verified", target, len(expected), "bytes")
        if options.launch:
            print(fs.send_and_wait_prompt(f'loader open "{target}"\r').decode(errors="replace"))
            time.sleep(1)
            import binascii
            packet = bytearray([4, 1, ord("W")] + [0] * 16)
            crc = 0
            for b in packet:
                crc ^= b
                for _ in range(8):
                    crc = ((crc << 1) ^ (7 if crc & 128 else 0)) & 255
            packet.append(crc)
            answer = fs.send_and_wait_prompt("vlink " + binascii.hexlify(packet).decode().upper() + "\r")
            print(answer.decode(errors="replace"))
            if b"VL4/0401" not in answer:
                sys.exit("Installed. Check the Flipper screen and open Vice Link manually.")


if __name__ == "__main__":
    main()
