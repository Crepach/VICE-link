# Building Vice Link

For a normal install, use the [prebuilt ZIP](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-0.8.1-win64-mntm012.zip). The steps below are for changing the code.

On Windows x64, install Git, Python 3.11 or newer, PowerShell 7 and Visual Studio 2022 Build Tools with MSVC x64 and the Windows SDK. Close the dashboard before replacing its executable. Run these commands in PowerShell from the project root.

```powershell
.\scripts\setup.ps1
.\scripts\build.ps1
.\.venv\Scripts\python.exe .\tests\dialogue.py
.\scripts\test.ps1
.\scripts\package.ps1
```

If Python isn't on PATH, pass its full path with `.\scripts\setup.ps1 -Python 'C:\path\to\python.exe'`. Setup puts uFBT and pyserial in `.venv`. It checks the hashes of the VISE headers, Momentum SDK and ARM toolchain in `.tools`. Output goes to `dist`. Run `.\scripts\build-pc.cmd` to rebuild only the plugin, dashboard and host tests.

The regular tests use a small VISE host. Close the game and dashboard first. They exercise the compiled plugin, wire format, transfers and commands. The host can't tell you whether the game's own implementation actually applied a command. Keep live test results separate.

## Optional hardware checks

Back up `/ext/apps_data/vicelink/`, exit the Flipper app, close qFlipper and connect one Flipper over USB. With the game and dashboard still closed, run

```powershell
.\.venv\Scripts\python.exe .\scripts\install-flipper.py --launch
.\scripts\test.ps1 -Usb
```

Add `--replace` to the installer command when updating an existing app. It backs up the old FAP in `build` and verifies the copy on the card. For a paired BLE device in Link mode, use `.\build\Tests.exe ble`.

## Where things live

- `flipper/` has the app, both languages, offline state and Trip.
- `pc/` has the Windows dashboard, USB and BLE connections and transfer journal.
- `plugin/` has the VISE plugin and travel commands.
- `tests/` has the host and protocol, dialogue and bridge checks.
- `scripts/` has setup, builds, packaging and the optional USB installer.

Keep SD data, sync journals, pairing keys, reports and game files out of commits. The [protocol notes](PROTOCOL.md) describe what crosses the link.
