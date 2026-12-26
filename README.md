# Vice Link

I wanted a reason to carry my Flipper Zero after closing GTA VI. So I made a little Tamagotchi-style app for Jason and Lucia. You can play as either of them, answer messages and make promises. When you get back to the game, you can put the points you earned towards their relationship.

It also works as a small dashboard and a remote for VISE in single-player. English and Russian are both built in.

**[Download Vice Link 0.8.1 for Windows and Flipper Zero](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-0.8.1-win64-mntm012.zip)** · [Installation and controls](docs/QUICKSTART.md) · [What's next](PLAN.md)

<img src="docs/letter-en.png" width="248" alt="A message from Lucia"> <img src="docs/chat-en.png" width="248" alt="Lucia replying to Jason"> <img src="docs/menu-en.png" width="248" alt="Vice Menu shortcuts">

## Getting started

**Live play requires [VISE](https://github.com/letilav0/VISE) to be installed first.** Vodka is optional. Other launchers work too if they load VISE and its plugins on the supported game build. The offline companion only needs the Flipper app.

1. Copy `vicelink.fap` to `SD Card/apps/Games/` with qFlipper. Open **Apps → Games → Vice Link** and pick a language and a character. That's all you need for offline play.
2. Close the game. Copy `ViceLink.asi` into the `plugins` folder of your active VISE installation. Enable Vice Link if your launcher has a plugin manager.
3. Close qFlipper, leave the app open on the Flipper and run `ViceLink.exe` on Windows. USB is the default. Try **Demo** first or load a save with Demo off and wait for **LIVE**.

The build I tested uses Windows x64, .NET Framework 4.8, game build 1.0.2.1, [VISE 0.9.7](https://github.com/letilav0/VISE/tree/v0.9.7) and [Momentum mntm-012](https://github.com/Next-Flip/Momentum-Firmware/releases/tag/mntm-012) on a Flipper Zero with a microSD card. The game, launcher, firmware and VISE are separate downloads.

**Upgrading from 0.8.0?** Replace the Windows app and plugin together. The old plugin could hang the game while loading a save. The Flipper app still says 0.8. That's expected.

## What you can do

- Press **OK** at home for messages, flirting, late-night conversations, promises and your journal. A promise lasts three hours, even with the Flipper app closed.
- Press **Down** to switch roles offline. In LIVE, switching characters in the game switches the partner on the Flipper.
- Press **Right → OK** for Vice Menu. You can fix your car, clear your wanted level, change the weather or call the first car in your VISE favorites. Hold **OK** on a command to pin it.
- Press **Left twice → OK** for Trip. Time a 0–100 km/h run, try to drive smoothly for 30 seconds or lose a pursuit in the same car.
- Switch to Bluetooth LE in **Settings → Link** if you'd rather play without the cable.

<img src="docs/sprint-en.png" width="248" alt="0–100 km/h timer"> <img src="docs/trip-en.png" width="248" alt="Driving challenges"> <img src="docs/drive-enlog.png" width="248" alt="Jason reacting to a run">

![The Windows dashboard in Demo mode](docs/dashboard-en.png)

## Before you sync

Back up your game save and `/ext/apps_data/vicelink/` first. The game relationship, your offline bond and your pending points are separate values. Transfers start in manual mode. Check the preview and use **Apply to game** on a spare save first. **Disable auto before loading any save.** The plugin can't reliably identify save slots.

## What still needs work

Two of the 14 menu commands failed in live testing. **Refill Armour** can say “Sent to VISE” without giving you armour. **To Waypoint** can return “Cancelled” on a clear road. See the [test notes](docs/TEST_PLAN.md) for what passed and what still needs a run.

[Build from source](docs/BUILD.md) · [Protocol](docs/PROTOCOL.md) · [MIT license](LICENSE)

Assisted by AI.
