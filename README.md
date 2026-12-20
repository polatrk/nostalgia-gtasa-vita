# Nostalgia

A mod menu for [GTA San Andreas on PS Vita 2.1][port]. Toggle invincibility, choose weapons and spawn vehicles.

## Installation

1. Check compatibility in the [latest release][release]. Close GTA and copy `Nostalgia.suprx` to `ur0:tai/`.
2. Back up your active taiHEN `config.txt` and add the lines below. If the section already exists, add only the plugin path.

```text
*GTASA0000
ur0:tai/Nostalgia.suprx
```

3. Restart your Vita and use a separate save slot.

Press **L + Up** to open the menu in the bottom right. Left and right switch tabs, up and down select an action. L and R change pages. Cross confirms and Circle closes the menu.

## Build

With VitaSDK and taiHEN installed, run `make` to build `build/Nostalgia.suprx`. Run `make test` to test the menu on your computer.

[port]: https://github.com/TheOfficialFloW/gtasa_vita/releases/tag/v2.1
[release]: https://github.com/polatrk/nostalgia-gtasa-vita/releases/latest
