# Vice Link 0.8.1

[Download the Windows x64 and Flipper Zero package](https://github.com/Crepach/VICE-link/raw/refs/heads/main/releases/ViceLink-0.8.1-win64-mntm012.zip)

This is the first public build here. It includes the Windows dashboard and VISE plugin at 0.8.1 and the Flipper app at 0.8 for Momentum mntm-012. The plugin no longer polls the game's internal save routines. That fixed the loading loop seen with 0.8.0.

Extract the ZIP and open `QUICKSTART.md`. If you're upgrading from 0.8.0, close the game and replace both PC files. You can keep the FAP.

Two live commands still have issues. Refill Armour can have no visible effect and To Waypoint can cancel. Turn off automatic relationship transfers before loading a save.

The ZIP's SHA-256 is `B47EAFBB62AE6FC73B60EE0F25CA4FC8920719785E449400530BDAFA90444507`. Checksums for the individual binaries are in `SHA256SUMS.txt` inside the archive.

[Installation](../docs/QUICKSTART.md) · [Test notes](../docs/TEST_PLAN.md) · [Plans](../PLAN.md)

Assisted by AI.
