"""Check every translation against the 128x64 display's custom 5x7 font."""
import re
from pathlib import Path

source = (Path(__file__).resolve().parents[1] / "flipper" / "dialogue.h").read_text(encoding="utf-8")
pairs = re.findall(r'\{"([^"]*)",\s*"([^"]*)"\}', source)
assert len(pairs) == 8 + 2 * 12 * 7 + 2 * 21 * 2 + 4 + 2 * 6
episodes = (Path(__file__).resolve().parents[1] / "flipper" / "episodes.h").read_text(encoding="utf-8")
extra = re.findall(r'\{"([^"]*)",\s*"([^"]*)"\}', episodes)
assert len(extra) == 20 * 7 + 10 * 3 + 10 * 2
pairs += extra
for number, (ru, en) in enumerate(pairs):
    for line, alphabet in [(ru, "А-Я"), (en, "A-Z")]:
        assert re.fullmatch("[" + alphabet + r" 0-9.,!?'-]+", line), line
        if number < 8:
            assert len(line) <= 20, line
        if len(line) > 20:
            cut = line.rfind(" ", 0, 21)
            assert cut > 0 and len(line[cut + 1:]) <= 20, line
print(f"PASS: {len(pairs)} Russian/English pairs, glyphs and line wrapping")

folder = Path(__file__).resolve().parents[1] / "flipper"
drive = (folder / "drive_ui.h").read_text(encoding="utf-8")
events = re.findall(r'\{"([^"]*)",\s*"([^"]*)"\}', drive)
assert len(events)==18
for i, pair in enumerate(events):
    for line in pair:
        if i<6 or len(line)<=20:
            assert len(line)<=20, line
        else:
            cut=line.rfind(" ",0,21)
            assert cut>0 and len(line[cut+1:])<=20, line
labels=[]
for filename in ("local_ui.h", "vicelink.c", "drive_ui.h"):
    labels += re.findall(r'TR\("([^"]*)",\s*"([^"]*)"\)', (folder / filename).read_text(encoding="utf-8"))
for ru,en in labels:
    assert ru and en and max(len(ru),len(en))<=20,(ru,en)
print(f"PASS: {len(events)} trip texts and {len(labels)} bilingual display labels")
