# Vice Link 1.0 test notes

## What was checked

- Built the Flipper app with the official release SDK 1.5.1 (API 88.2) and Momentum mntm-012 (API 87.1). The physical Flipper ran Momentum. No firmware was flashed.
- On the device, tried both roles and languages, the guide, chat, role switching and saved settings. The existing profile opened. The Windows dashboard was rendered in both languages.
- USB carried test-host telemetry through the plugin and bridge to the device. Demo and standby worked. Two Demo connections to an already paired BLE device worked. USB was restored afterwards.
- Sent twelve driving events from a test fixture to a separate profile on the physical Flipper. After a restart offline, the first and eighth entries were in the right order with the original partner. The SD records also matched.
- All fourteen commands passed on the test host. Coverage includes delayed scene readiness, an automatically cleared marker, water, link loss, missing armour, readback and replay protection. Automated dialogue checks cover 634 English and Russian text pairs, 18 trip texts and 190 display labels.
- Loaded a copy of a save in single-player during development. Live telemetry worked. A character without armour showed no gain. One run ended in a graphics driver crash. The next run reached gameplay with frame generation off in the test copy.
- **Open in game** — damaged and full vests, real waypoint travel on foot and in a vehicle. No live travel test was performed for 1.0. Repeat save persistence and live Bluetooth commands before relying on them. The 0.8 series had 34 user-reported passes, including live relationship transfers.

Use the [interactive checklist in Russian](TEST_PLAN.html) locally or mark a fresh run below. A host test cannot confirm a visible game effect.

## Before testing

- [ ] 0.1 Back up a single-player game save and use a spare slot.
- [ ] 0.2 Copy the Flipper app data and Windows sync journal if present. Don't delete old receipts.
- [ ] 0.3 Check the PC files are 1.0.0, the FAP is 1.0 and the Flipper clock is correct. Close qFlipper and serial tools.
- [ ] 0.4 Record the character, slot, USB or BLE, in-game relationship and pending balance.

- [ ] 0.5 Check the VISE folder from the dashboard. Verify missing, disabled and installed files without writing to that folder.

## Offline and Demo

- [ ] 1.5 Open Quick Guide in both languages. Test Back and OK. Confirm it appears on first launch.
- [ ] 1.6 In Chat choose the second reply, wait five seconds and check for a follow-up. Repeat as the other hero. Check journal playback. A special scene is suppressed when it appears in the latest six entries.
- [ ] 1.7 Compare Local bond and To sync in Settings with Game on the LIVE home page.

- [ ] 1.1 Start without a cable, choose Jason, then press Down to play as Lucia. The partner should change.
- [ ] 1.2 Change the language and restart. Check that the setting persists on Trip, then switch back.
- [ ] 1.3 Connect USB, start Demo with the game closed and open Trip. Look for changing data.
- [ ] 1.4 Exit Demo. The real balance and journal should be unchanged.

## In the game

- [ ] 2.1 Start with auto disabled. Load a spare save with Vice Link enabled. Check for normal gameplay, LIVE and the correct partner.
- [ ] 2.2 Compare health, wanted level, car and relationship on both screens. Change heroes mid-conversation and check the new partner.
- [ ] 2.3 Cancel a command with Back, then switch vehicles before confirming a new one. Neither should run.

## Relationships

- [ ] 3.1 With a whole point available, verify the preview and cancel. Check both balances.
- [ ] 3.2 Apply once, wait five seconds and reconnect. Verify the change happened exactly once.
- [ ] 3.3 Save to a spare slot and reload with auto off. Compare the game value. Stop here if the change didn't persist.
- [ ] 3.4 Enable auto, disconnect, earn a whole point and reconnect to the same session. Only the whole amount should move once.
- [ ] 3.5 Check a second transfer. With no whole points pending, check session changes. Turn auto off manually before loading any save.
- [ ] 3.6 If Review transfer appears, compare the journal and save before deciding. Don't force an outage on a real save.

## Vice Menu

Check the actual effect after each confirmation. Record the Flipper status separately.

- [ ] 4.1a Restore health below full health.
- [ ] 4.1b Refill armour. Compare missing, damaged and full armour. Only a gain should display Verified.
- [ ] 4.1c Clear an active wanted level.
- [ ] 4.2a Repair a damaged car and check the tyres and engine.
- [ ] 4.2b Refuel a partly empty car.
- [ ] 4.3a Turn invincibility on for the current character.
- [ ] 4.3b Turn invincibility off and check normal damage returns.
- [ ] 4.4a Set noon.
- [ ] 4.4b Set midnight.
- [ ] 4.4c Choose clear weather.
- [ ] 4.4d Choose rain.
- [ ] 4.4e Set sunrise at 06:00.
- [ ] 4.5 Check that To Waypoint is unavailable without a pin. Set one on a flat, dry road. Try on foot and in a stopped vehicle. Check position and height.
- [ ] 4.6 Star a car in VISE and request the first favorite. Confirm the model appears.
- [ ] 4.7 Change the pinned Flipper shortcut. Hold OK at home and check which command appears before confirming.

## Trip

- [ ] 5.1 Stop in LIVE until the timer arms, accelerate past 100 km/h and repeat faster. Check last and best times.
- [ ] 5.2 Leave the car or disconnect before 100. The interrupted run should not count.
- [ ] 5.3a Drive at 60–80 km/h for 30 seconds with no wanted stars, hard braking or damage. Check the smooth driving goal.
- [ ] 5.3b Start and escape a pursuit in the same car. Check the goal.
- [ ] 5.4 Read the partner reaction. Generate more than eight events, close the app and reopen offline. Verify the latest eight events, partners, goals and record.

## Bluetooth LE

- [ ] 6.1 With auto off, pair VL-… through Windows, switch the dashboard to Bluetooth and unplug USB.
- [ ] 6.2 Check Demo speed updates, then LIVE and one confirmed command.
- [ ] 6.3 Disable Windows Bluetooth for ten seconds. Check offline mode, reconnect and verify no command repeats.
- [ ] 6.4 Switch both ends back to USB and check the balance and journal. Test auto over BLE only after 3.3 passes on a copy.

For a bug report include versions, transport, character, the steps you took, elapsed time and the exact message. Keep pairing keys, private files and saves out of public issues.
