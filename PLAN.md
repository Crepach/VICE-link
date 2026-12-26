# What's next for Vice Link

## 0.8.1 so far

Loading a save works again. USB, Bluetooth LE, reconnecting, manual and automatic relationship transfers and 12 of the 14 menu commands worked in the live test. The timer, interrupted runs, smooth driving and escaping a pursuit also passed. The [test notes](docs/TEST_PLAN.md) cover the remaining checks.

## First, fix the two commands

- [ ] **Refill Armour.** Try it with no armour equipped, with damaged armour and with a full set. Check the value after the request so the Flipper can tell you whether it actually changed.
- [ ] **To Waypoint.** Find out which check cancels the move. Report a useful reason and retest on foot and in a car. Keep the checks for water, steep ground and a lost connection.
- [ ] **Trip history.** Record more than eight events, close the app and reopen it offline. Check which events survived and whose reactions they show.

## Conversations

This is the part I want to spend the most time on. Jason and Lucia should sound different even if you cover up the names.

- [ ] Rewrite the everyday exchanges in English and Russian. Give both characters their own ways of flirting, joking, getting annoyed and making up.
- [ ] Add more follow-up lines. Let an earlier choice, a kept promise or a long absence change how the next conversation starts.
- [ ] Cut down on repeats during short sessions. Play through both roles offline and check the line breaks on a real Flipper.

## Using it on a Flipper

- [ ] Make it easier to follow who asked the question, which reply you're picking and how the other person reacted.
- [ ] Review the buttons and back navigation across the inbox, journal and Vice Menu. Show when a command needs a second press.
- [ ] Make the difference between offline progress, pending points and the in-game value clearer on the small screen.

## Windows app and smaller fixes

- [ ] Tidy up the layout, spacing and text in both languages. Put connection status, the active character and transfer controls where you can see them at a glance.
- [ ] Give useful feedback when the Flipper disconnects, a save needs review or a command can't run.
- [ ] Keep checking USB and Bluetooth reconnects, old SD profiles and short labels as the UI changes.

These are plans. No release date yet.
