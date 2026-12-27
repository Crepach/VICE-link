<img align="right" src="docs/vice-link.png" width="116" height="116" alt="Vice Link pixel art with two faces, a heart and a car">

# Vice Link

I wanted a reason to carry my Flipper Zero after closing GTA VI. So I made a little Tamagotchi-style app for Jason and Lucia. You can play as either of them, answer messages and make promises. When you get back to the game, you can put the points you earned towards their relationship.

It also works as a small dashboard and a remote for VISE in single-player. English and Russian are both built in.

**[Download Vice Link 1.0.0 for Windows and Flipper Zero](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-1.0.0-win64-mntm012.zip)** · [PC files only](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-1.0.0-pc.zip) · [Installation and controls](docs/QUICKSTART.md) · [All features](#what-you-can-do) · [What's next](PLAN.md)

<img src="flipper/screenshots/home.png" width="248" alt="Lucia with unread mail"> <img src="flipper/screenshots/chat.png" width="248" alt="Choosing a reply as Jason"> <img src="flipper/screenshots/menu.png" width="248" alt="Vice Menu shortcuts">

## Getting started

**Live play requires [VISE](https://github.com/letilav0/VISE) to be installed first.** Vodka is optional. Other launchers work too if they load VISE and its plugins on the supported game build. The offline companion only needs the Flipper app.

1. Copy `vicelink.fap` to `SD Card/apps/Games/` with qFlipper. Open **Apps → Games → Vice Link** and pick a language and a character. That's all you need for offline play.
2. Close the game. Copy `ViceLink.asi` into the `plugins` folder of your active VISE installation. Enable Vice Link if your launcher has a plugin manager.
3. Close qFlipper, leave the app open on the Flipper and run `ViceLink.exe` on Windows. USB is the default. Try **Demo** first or load a save with Demo off and wait for **LIVE**.

The build I tested uses Windows x64, .NET Framework 4.8, game build 1.0.2.1, [VISE 0.9.7](https://github.com/letilav0/VISE/tree/v0.9.7) and [Momentum mntm-012](https://github.com/Next-Flip/Momentum-Firmware/releases/tag/mntm-012) on a Flipper Zero with a microSD card. The game, launcher, firmware and VISE are separate downloads.

**Upgrading from 0.8?** Back up the entire Flipper data folder before updating all three files. The 1.0 app reads your previous profile. Older builds may reject a profile containing new conversations.

## New in 1.0

There are now 48 chat scenes with three replies each. Miss a promise or stay away for a while and your partner may bring it up. Both languages have a quick guide under Settings. The PC dashboard now has a **VISE ?** button to check whether the plugin is in the right folder.

## What you can do

[Offline companion](#two-roles-one-relationship) · [Windows dashboard](#windows-and-the-live-dashboard) · [Vice Menu](#all-14-vice-menu-commands) · [Trip](#trip-records-and-challenges) · [Relationship transfers](#transferring-relationship-points)

| Mode | What you need | What you can do |
| --- | --- | --- |
| Offline | Flipper Zero and a microSD card | Play either role, answer letters, make promises and revisit your journals and driving records. |
| Standby | Flipper and the Windows app | Keep playing locally while the dashboard waits for a playable character. |
| Demo | Flipper and the Windows app | Try simulated telemetry and a separate temporary profile. Game commands and transfers are disabled. |
| LIVE | Windows app, supported single-player game and VISE with ViceLink.asi | Follow the active character, use the dashboard, take driving challenges, send commands and optionally transfer relationship points. |

### Two roles, one relationship

Pick **Jason** and the cat on your home screen is Lucia. Pick **Lucia** and you see Jason. Press **Down** at home to swap roles offline. Each partner has a different portrait, favorite activities, an inbox and a journal. In LIVE the app follows character switches automatically.

The portrait reacts to sleep, mood and recent interactions. Open **Local** to see Mood, Trust, Love, Spark, Play and Energy. Both partners' Trust and Love scores determine a shared local bond. It has six stages, from Cold to Inseparable. A rough drive, a police chase or low health can change your partner's mood.

### The partner menu

Press **OK** at home. If there's an unread message, the menu opens on Inbox. You can leave it for later.

- **Actions** has eight choices. Flirt, blow a kiss, tell a spicy joke, play Truth or Dare, grant a wish, start a chat, show affection or send a goodnight text. A tired or upset partner can turn you down. A goodnight text puts them to sleep for six hours if they accept it.
  - **Start a Chat** has 48 scenes across both roles, each with three replies. You see who's talking and which reply you're about to send. A playful reply, a kept or missed promise, or twelve hours away can change the next conversation.
- **Inbox** holds one unread letter per partner. Letters can refer to an argument, a souvenir or something your partner likes. Some invite you to the beach, a drive-in or a lighthouse. These conversations happen on the Flipper and don't send anything through the in-game phone.
- **Promise** gives you three hours to chat, show affection or blow a kiss. Keep your word for an extra point. Miss the deadline and you can lose two points. The clock keeps running while the app is closed.
- **Just Us** unlocks a scene at each bond stage. **After Dark** offers late-night conversations between 20:00 and 06:00 on the Flipper clock.
- **Album** holds ten keepsakes per partner. **Badges** tracks ten milestones, including keeping a promise, making up and going on all three dates.
- **Journal** keeps the last twelve entries per partner. Replay a conversation to see your choice and the response without earning the same reward again.

The app saves progress to the microSD card and catches up on sleep, messages and deadlines when you reopen it. Press **Up** on a main tab to mute or restore vibration and light alerts. **Settings** also has the language selector, USB/BLE switch and quick guide. Hold **Back** to quit.

<img src="flipper/screenshots/roles.png" width="248" alt="Choose Jason or Lucia"> <img src="flipper/screenshots/local.png" width="248" alt="Six local stats and shared bond"> <img src="docs/letter-en.png" width="248" alt="A letter from Lucia">

### Windows and the live dashboard

Connect over USB or pair the Flipper over Bluetooth LE. The Windows app and Flipper have independent English and Russian settings. **VISE ?** checks for the loader and plugin files. You can select the game folder manually if the automatic check misses it.

On the Flipper, **Home** shows the other character's temperament, the in-game relationship, whether you're together and the distance between you when available. **Dash** shows speed, health, engine condition and wanted stars. The Windows window adds a speed graph, the current character and vehicle status, connection details, local partner stats, your top VISE vehicle and transfer controls.

![The Windows dashboard in Demo mode](docs/dashboard-en.png)

### All 14 Vice Menu commands

Press **Right → OK** at home. Use **Up / Down** to select a command and **Left / Right** to change groups. Press **OK** to review and **OK** again to send, or **Back** to cancel. Hold **OK** on a command to pin it. Hold **OK** at home to review that shortcut. Your pinned command is separate from the favorite vehicle in VISE.

| # | Vice Menu | What it does |
| --- | --- | --- |
| 01 | Restore Health | Restores health for the active character. |
| 02 | Refill Armour | Refills equipped armour and checks that the total increased. Equip a vest first. |
| 03 | Clear Wanted | Removes the current wanted level. |
| 04 | Repair Car | Repairs the current vehicle, including the tyres, engine, body and fuel tank. |
| 05 | Refuel | Fills the current vehicle's tank. |
| 06 | Invincible On | Enables invincibility for the active character. |
| 07 | Invincible Off | Restores normal damage for that character. |
| 08 | Noon | Sets the game clock to 12:00. |
| 09 | Midnight | Sets the game clock to 00:00. |
| 10 | Clear Sky | Requests clear weather. |
| 11 | Rain | Requests rain. |
| 12 | Sunrise | Sets the game clock to 06:00. |
| 13 | To Waypoint | Tries to move the character or current vehicle to a map pin. Checks the ground, slope, water and connection first. |
| 14 | Top Favorite Car | Requests the first vehicle in your VISE favorites. Leave room beside you. |

Close the in-game VISE menu before sending a command. A dash marks an unavailable action. **Verified** means the plugin checked the result. **Sent to VISE** means it sent the request without confirming the effect. Check the game before retrying. Commands require LIVE and aren't saved for later.

### Trip, records and challenges

Press **Left twice → OK** at home. The Trip page tracks top speed, chases and time in game for the session. Stop until you see **Go!**, then accelerate. The timer shows the current run and keeps your last and best 0–100 km/h times. Leaving the car or losing the link interrupts a run.

Earn a star for each challenge. Reach 100 km/h in ten seconds, hold 50–100 km/h for 30 seconds without wanted stars, hard braking or damage, or escape a pursuit in the same car.

The log keeps the last eight events, including chases, escapes, sprints, smooth driving, hard braking and engine damage. Scroll with **Up / Down** to see the time and the partner's reaction. Your best time, goals and log stay available offline. Driving can change local mood without adding or spending transfer points.

<img src="docs/sprint-en.png" width="248" alt="0–100 km/h timer"> <img src="flipper/screenshots/trip.png" width="248" alt="Driving challenges"> <img src="docs/drive-enlog.png" width="248" alt="Jason reacting to a run">

### Transferring relationship points

**Local bond** is the pair's progress on the Flipper. **To sync** is the balance available for transfer. **Game** is the relationship in the loaded save. The game receives only the approved change to that relationship. Temperament, reputation, conversations, collections and driving records stay separate.

Points accrue in half steps. Daily gains are capped at six points and losses at three. Only whole points that fit within the game's 0–100 range transfer. For example, 56 in the game and +4.5 pending gives a preview of 60. After confirmation, +0.5 remains on the Flipper.

Use **Apply to game** for a single transfer or opt into **Enable auto** for the current session. A PC journal and receipts guard against duplicate transfers. If **Review transfer** appears after an interruption, compare the saved values before deciding whether the transfer went through.

### Before you sync

Back up your game save and `/ext/apps_data/vicelink/` first. Transfers start in manual mode. Check the preview and use **Apply to game** on a spare save first. **Disable auto before loading any save.** The plugin can't reliably identify save slots.

## What still needs work

**Refill Armour** needs a vest. It now checks for an increase before reporting success. I still need a live run with a damaged vest. **To Waypoint** has new ground checks and better feedback. The updated command passed the test host, but still needs a live run. See the [test notes](docs/TEST_PLAN.md).

## Trademarks and intellectual property

Vice Link is an independent, unofficial fan project. It is not affiliated with, sponsored by, endorsed by or approved by Take-Two Interactive Software, Inc., Rockstar Games, Flipper Devices Inc. or the VISE developers.

All third-party trademarks, names, logos, characters, artwork and other intellectual property belong to their respective rights holders. This includes the rights of Take-Two Interactive Software, Inc. and its affiliates in Grand Theft Auto, GTA and related characters and branding. The MIT license for Vice Link grants no rights to third-party material.

[Build from source](docs/BUILD.md) · [Protocol](docs/PROTOCOL.md) · [MIT license](LICENSE)

Assisted by AI.
