# Vice Link protocol 4

The 1.0 app keeps the 20-byte version 4 frame. Two extra command bits travel in the unused part of a LIVE packet when there's no transfer receipt. Letters, journals, deadlines and collections stay on the SD card. Only the net change in half points is available for transfer. Demo uses a separate profile with zero transaction ID and zero pending balance.

## VISE to Windows

`Local\ViceLink.Telemetry.2` contains three aligned 64-bit words. The plugin publishes at up to 10 Hz from the script tick. All multibyte fields are little-endian. The high halves of the player and partner words are matching GetTickCount timestamps in milliseconds. The partner is published before the player. The bridge checks both timestamps, rereads the player and rejects frames older than two seconds.

Offset 16 holds the process ID in the low half and the session generation in the high half. In 0.8.1 the generation changes when the hero or actor handle changes, the actor disappears, health goes to zero or becomes unknown, or ticks pause for at least 1.5 seconds. Session zero blocks transfers. The plugin doesn't query internal save routines. A generation can't reliably identify a save slot.

| Bits | Player at offset 0 |
| --- | --- |
| 0–1 | Unknown 0, Jason 1, Lucia 2 |
| 2–8 | Health percentage, 127 unknown |
| 9–11 | Wanted level 0–6, 7 unknown |
| 12 | In vehicle |
| 13–22 | Rounded km/h, 1023 unknown |
| 23–29 | Engine percentage, 127 unknown |
| 30 | Valid player |
| 31 | VISE menu open |

| Bits | Partner at offset 8 |
| --- | --- |
| 0–6 | Relationship 0–100, 127 unknown |
| 7–8 | Tier 1–3, 0 unknown |
| 9–10 | Temperament low 1, medium 2, high 3, unknown 0 |
| 11–12 | Group unknown 0, apart 1, together 2 |
| 13 | Phone active |
| 14–15 | Partner ID |
| 16–31 | Distance in metres, 65535 unknown |

Temperament needs exactly one matching predicate. Group and distance checks require an active partner with a distinct, valid actor. The [VISE SDK](https://github.com/letilav0/VISE/tree/v0.9.7/sdk/include) supplies the native interface.

## Windows and Flipper

USB uses CDC at 115200, 8N1 with DTR. Send `vlink ` followed by 40 uppercase hex digits and a carriage return. A reply is `VL4/` plus 40 digits or `VL4/ERR`. A standby frame with sequence 1 is `vlink 0401570000000000000000000000000000000038`.

BLE carries the raw 20 bytes in a paired GATT service. Windows writes with response, then reads without caching and checks the sequence and mode.

| GATT endpoint | UUID |
| --- | --- |
| Service | `650ca410-8bf1-44db-b944-750bad3310a3` |
| Write | `650ca411-8bf1-44db-b944-750bad3310a3` |
| Read | `650ca412-8bf1-44db-b944-750bad3310a3` |

| Bytes | Windows to Flipper |
| --- | --- |
| 0–1 | Version 4, sequence |
| 2 | W standby, D demo, L live |
| 3–6 | Player word |
| 7–10 | Partner word |
| 11–14 | Receipt ID or zero |
| 15–16 | Signed int16 delta if there is a receipt. Otherwise in LIVE, byte 16 can be 0xA8 with commands 13 and 14 in bits 0 and 1 of byte 15 |
| 17–18 | Command bits 0–11, result 12–14, context change 15 |
| 19 | CRC-8 |

| Bytes | Flipper to Windows |
| --- | --- |
| 0–1 | Version and matching sequence |
| 2–3 | Role 0–2, page 0–15 or 0x80 plus one-shot command ID |
| 4–9 | Mood, trust, love, attraction, playfulness, energy |
| 10–11 | Signed balance in half points |
| 12–15 | Unsigned transaction ID |
| 16–18 | Local bond, SD error, request mode |
| 19 | CRC-8 |

The CRC covers bytes 0–18 with polynomial 0x07 and initial value zero. Standby sends zero player and partner words. Standby and Demo ignore receipts. The Flipper only advertises an ID after persisting it. On receipt it subtracts the signed delta and rotates the ID. A duplicate with the old ID has no effect. Nested companion screens report journal page 3.

## Relationship writes

`Local\ViceLink.Bond.2` is available when the lock check and setter exist. Its four 64-bit words hold PID, request, response and expected session. The upper half of the request and response is the same GetTickCount timestamp. Request bits 0–1 hold the hero, 2–8 the baseline, 9–15 the target and 16–31 the marker 0x564C. Responses are 1 for verified, 2 for rejected before write or 3 for uncertain.

The bridge requires authorization and journals the transfer first. The plugin rejects stale requests at one second, mismatched player, partner, session or baseline, an open menu and locked levels. A single setter call runs on the script thread. Later ticks check the result for up to 1.6 seconds without blocking. Resending a receipt to the device doesn't repeat the game write.

## Menu requests

`Local\ViceLink.Menu.2` has six 64-bit words for PID, request, response, availability, model key and request heartbeat. The request and response use the same timestamp in their upper halves. Request bits 0–7 hold the ID, 8–9 the hero, 10–15 the marker masked from 0xA000 and 16–31 the context. Availability includes a bit per command, the context and frame timestamp. The session, hero, actor, vehicle, waypoint and top favorite model can change that context.

IDs 1–14 in order are health, armour, clear wanted, repair, fuel, invincibility on, invincibility off, noon, midnight, clear weather, rain, sunrise, waypoint and favorite car. The corresponding bit is `1 << (ID - 1)`. Results are 0 pending, 1 verified, 2 sent, 3 blocked, 4 unknown, 5 no equipped armour, 6 unsafe ground and 7 missing waypoint. The result uses bits 4 through 6 of byte 18. Bit 7 is independent. Use a matching 1.0 FAP and bridge because 0.8 rejects the new results.

Armour uses the positive capacities of equipped zones and verifies an increase in the total on a later tick. Waypoint travel waits for collision, rejects water and steep ground and checks arrival against the original entity. A pin that clears after movement is ignored until verification finishes. A pin lost before movement cancels the request.

The Flipper sends a confirmed command once. Standby and Demo have zero masks and results. The bridge checks the fresh frame, PID, role and context. The plugin rejects replays, requests older than 750 ms and invalid contexts. Commands 13 and 14 also need a heartbeat with the request timestamp in the high half and the last exchange time in the low half. A 950 ms interruption cancels preparation. These commands do not use the relationship journal.

The bridge reads the first entry in the VISE [favorites store](https://github.com/letilav0/VISE/blob/v0.9.7/plugins/vise-menu/src/vehicle_favorites.hpp). It uses the low word of MurmurHash3 x64 128 over the lowercase model name. [Vehicle request acceptance](https://github.com/letilav0/VISE/blob/v0.9.7/hosts/test-host/vehicle_create_tests.cpp) doesn't prove the car appeared. The favorites file is read-only to Vice Link.
