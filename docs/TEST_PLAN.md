# Vice Link 0.8.1 test notes

The original 0.8 checklist had 41 entries. The live report and the follow-up driving run give **34 passes, 2 failures, 4 skipped setup items and 1 open check**. These are results on one setup. The original form still says 0.8.0. The VISE log recorded plugin 0.8.1.

[Download the original interactive checklist in Russian](https://github.com/Crepach/VICE-link/raw/refs/heads/main/docs/TEST_PLAN.html) and open it locally if you want to mark your own run. The English checklist below is a fresh run, with the previous results recorded separately.

| Area | Passed | Failed | Still to check |
| --- | ---: | ---: | --- |
| Offline app, languages and Demo | 4 | 0 | |
| LIVE telemetry and controls | 3 | 0 | |
| Relationship transfers | 6 | 0 | |
| Vice Menu and pinned command | 13 | 2 | Armour and waypoint need fixes |
| Trip | 4 | 0 | 5.4, history and reactions after restart |
| Bluetooth LE | 4 | 0 | |

**Refill Armour (02)** returned “Sent to VISE” without visible armour. **To Waypoint (13)** returned “Cancelled”. The exact cause of the cancellation is unknown. A successful host simulation isn't enough to close either issue.

## Before testing

- [ ] 0.1 Back up a single-player game save and use a spare slot.
- [ ] 0.2 Copy the Flipper app data and Windows sync journal if present. Don't delete old receipts.
- [ ] 0.3 Check the PC files are 0.8.1, the FAP is 0.8 and the Flipper clock is correct. Close qFlipper and serial tools.
- [ ] 0.4 Record the character, slot, USB or BLE, in-game relationship and pending balance.

## Offline and Demo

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
- [ ] 4.1b Refill armour. Compare before and after with and without armour equipped.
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
