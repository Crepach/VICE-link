# How to install Vice Link 1.0.0

If you just want the offline companion, follow step 1. You can play on the Flipper without starting Windows or the game.

## What to download

[Get the 1.0.0 ZIP](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-1.0.0-win64-mntm012.zip) and extract it. The full package includes a Flipper app for Momentum mntm-012. Already have a compatible Vice Link 1.0 app on your Flipper? Use the [PC-only ZIP](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-1.0.0-pc.zip) and start at step 2.

| File | Where it goes |
| --- | --- |
| `vicelink.fap` | Flipper microSD card, under `apps/Games/` |
| `ViceLink.asi` | The active VISE `plugins` folder |
| `ViceLink.exe` | Anywhere convenient on the Windows PC |
| `SHA256SUMS.txt` | Checksums for the binaries included in your ZIP |

Tested with a Flipper Zero F7 running Momentum mntm-012 (API 87.1), Windows x64 with .NET Framework 4.8, VISE 0.9.7 and game build 1.0.2.1 in single-player. Other firmware may need a rebuild. No Python or compiler is needed for the prebuilt files.

If you're updating, close the game and the Windows app first. Back up your game save, `/ext/apps_data/vicelink/` on the Flipper and `%LOCALAPPDATA%\ViceLink\sync` on the PC if it exists. Keep the whole Flipper folder together. It contains two alternating copies of the profile and a separate trip log.

## 1. Put it on the Flipper

1. Set the Flipper's clock. Messages, sleep and promises use it.
2. Connect with a USB data cable and open qFlipper. Exit Vice Link on the device if it's already running.
3. In the file manager, open **SD Card → apps → Games**. Copy `vicelink.fap` there. Close qFlipper.
4. Open **Apps → Games → Vice Link**. Choose English or Russian and pick Jason or Lucia.

First time here? Press **OK** to step through the quick guide or **Back** to skip it. The guide is always available in Settings. Returning players keep their language, favourite command and progress. Update the app, plugin and dashboard together. A 1.0 journal can contain scenes that older versions cannot open.

**OK** opens the partner menu. Use **Up / Down** to pick an item, **Left / Right** to turn the page and **Back** to cancel. Hold **Back** to exit. Press **Down** on the home screen to switch roles offline. To change the language later, press **Left → OK** at home and open **Language** in Settings.

### Things to try offline

- Try all eight actions. Flirt, blow a kiss, tell a spicy joke, play Truth or Dare, grant a wish, start a chat, show affection or send a goodnight text. An accepted goodnight text starts six hours of sleep.
- The **Local** page shows Mood, Trust, Love, Spark, Play and Energy. The pair's shared local bond averages both partners' Trust and Love. Each partner has ten keepsakes, ten badges and a journal of twelve entries.
- There are 48 chat scenes across both roles. Choosing the second reply, keeping or missing a promise, or being away for twelve hours can lead to a follow-up. Letters and replies stay on the Flipper. They do not use the game's phone.
- In **Actions**, choose **Start a Chat**. Pick one of three replies. You can reopen a conversation in **Journal** without earning the points twice.
- Check **Inbox**. Each partner can have one letter waiting. You can leave a letter unanswered. After an argument, try a kind reply or **Show Affection**.
- A **Promise** lasts three hours in real time, including time with the app closed. Fulfilling one gives an extra point. Missing one costs two. There are no background alerts.
- **Just Us** unlocks more scenes as your local bond grows. **After Dark** is available between 20:00 and 06:00. Check **Album** and **Badges** for keepsakes and goals.

## 2. Connect to the game over USB

**Live play requires [VISE](https://github.com/letilav0/VISE) to be installed first.** Vodka is optional. Other launchers work too if they load VISE and its plugins on the supported game build. The offline companion only needs the Flipper app.

1. With the game closed, find the active VISE installation folder containing the `vise_core.dll` you use. Put `ViceLink.asi` in its `plugins` subfolder. If you disabled Vice Link in the launcher, make sure you have only one copy and enable the updated plugin.
2. Open Vice Link on the Flipper. Close qFlipper and any serial terminal using its USB port.
3. Run `ViceLink.exe`. It starts in USB mode. **VISE ?** checks for the loader and plugin in nearby folders or the Vodka configuration. You can also select your game folder manually. This only checks files. LIVE confirms the plugin is actually running. **RU / EN** changes the PC language independently.
4. Try Demo if you want to check the connection first. It has separate temporary data. Exit Demo, launch the game normally and load a character. The dashboard should say **LIVE**. The Flipper now follows your active character and shows the other partner.

If you used 0.8.0, check `vise.log` for `[ViceLink] 1.0.0 telemetry ready`. The earlier plugin could get stuck during save loading. If loading fails again, disable Vice Link in your plugin manager or move `ViceLink.asi` out of `plugins` with the game closed before your next attempt and keep a copy of the log.

## 3. Switch to Bluetooth LE if you want

On the Flipper press **Left** from home, then **Settings → OK → Link → OK**. Pair **VL-…** in Windows Bluetooth settings and compare the pairing codes. Click **Switch to Bluetooth** in the Windows app. Once the readings update, unplug USB.

To switch back, toggle **Link** on the Flipper and click **Switch to USB** on the PC. If more than one paired VL device is present, the dashboard won't guess which one to use. The normal Bluetooth profile returns when you exit the Flipper app. Keep `link.keys` private.

## 4. Try the dashboard, menu and Trip

The dashboard shows your speed, health, wanted level, engine condition and available partner information. Missing values can appear while a character is loading.

**Vice Menu** opens with **Right → OK** from home. Use **Up / Down** to pick a command and **Left / Right** to change groups. Tap **OK** to review, then **OK** again to send. **Back** cancels. Hold **OK** on a command to pin one shortcut. Hold **OK** at home to review that favorite.

Close the in-game VISE menu before sending anything. Commands require LIVE and aren't queued for later. For **Top Favorite Car**, star a vehicle in VISE and leave space to your right. The bridge reads the first entry in `%LOCALAPPDATA%\VISE\favorites.json`. This vehicle and your pinned Flipper command are separate favorites.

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

**Sent to VISE** means the game received a request. Check the effect before repeating it. **Refill Armour** works on equipped parts only. A missing vest gives **Equip armour first**. Full or unchanged armour can show **Not verified**. **To Waypoint** needs a map pin, dry ground and a stable connection. If you see **Unsafe ground**, try a different spot. The [test notes](TEST_PLAN.md) list the live cases still open.

**Trip** opens with **Left twice → OK**. Stop the car until the timer is armed, then accelerate to 100 km/h. Timing uses the frames received by the Flipper, so expect some variation. Change pages with **Left / Right** and scroll events with **Up / Down**. Try a 0–100 run in ten seconds, 30 seconds of smooth driving at 50–100 km/h or escaping a pursuit in the same car. Trip reactions can affect the partner's local mood. They don't spend transfer points.

The last and best sprint times, completed challenges and eight most recent road events stay on the microSD card. The log shows reactions to chases, escapes, sprints, smooth driving, hard braking and engine damage.

## 5. Transfer relationship points

**Start on a spare save and leave auto off.** On the Flipper, open **Settings** to see **Local bond** and **To sync**. The first is your progress with the companion. The second is your pending balance. **Game** on the LIVE home screen is the relationship in the loaded save.

Daily gains are capped at six points and losses at three. For example, with 56 in the game and +4.5 on the Flipper, the preview shows 60. After a successful transfer, +0.5 stays on the Flipper. Only the part that fits between 0 and 100 is applied. The app leaves temperament and reputation alone.

1. With LIVE active, check the character, save and preview. Click **Apply to game** and confirm once.
2. Wait for the result. Check the value in the game and the amount left on the Flipper. Save in a spare slot and reload to check that the change stuck.
3. If you want automatic transfers, click **Enable auto** only after that check. Authorization lasts for the detected session and can include a reconnect. **Turn it off before loading any save.** The plugin can't read a reliable slot ID.

If you see **Review transfer**, check the original and expected values. If the game already has the target value, confirm the receipt. If you know the original value is still there, archive the unapplied request before a manual retry. If unsure, stop and keep the sync journal. Deleting it or restoring an older SD backup can make spent points appear available again.

## If something goes wrong

- **No connection** — close qFlipper, check the cable and match the link mode on both devices. After about three seconds without frames the Flipper returns to offline play.
- **Standby** — exit Demo, wait for a playable character and check that VISE loaded the right ASI. Only the supported game build is accepted.
- **SD ERR** — check free space and the card before transferring anything. Back up the entire data folder before attempting recovery.
- **Removing Vice Link** — close the game and dashboard, disable the plugin and remove the FAP if you want. Keep your backups and sync history.

## Trademarks and intellectual property

Vice Link is an independent, unofficial fan project. It is not affiliated with, sponsored by, endorsed by or approved by Take-Two Interactive Software, Inc., Rockstar Games, Flipper Devices Inc. or the VISE developers.

All third-party trademarks, names, logos, characters, artwork and other intellectual property belong to their respective rights holders. This includes the rights of Take-Two Interactive Software, Inc. and its affiliates in Grand Theft Auto, GTA and related characters and branding. The MIT license for Vice Link grants no rights to third-party material.

[Full feature list](https://github.com/Crepach/VICE-link#what-you-can-do) · [Test notes](https://github.com/Crepach/VICE-link/blob/main/docs/TEST_PLAN.md)
