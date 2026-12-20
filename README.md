# Nostalgia

## Français

Menu en français pour [GTA San Andreas sur PS Vita 2.1][port]. Active l’invincibilité, choisis tes armes et fais apparaître des véhicules.

### Installation

1. Vérifie la compatibilité dans la [dernière release][release]. Ferme GTA et copie `Nostalgia.suprx` dans `ur0:tai/`.
2. Sauvegarde le `config.txt` actif de taiHEN et ajoute les lignes ci-dessous. Si la section existe, ajoute seulement le chemin du plugin.

```text
*GTASA0000
ur0:tai/Nostalgia.suprx
```

3. Redémarre la Vita et lance une partie sur une sauvegarde séparée.

**L + Haut** ouvre le menu en bas à droite. Gauche et droite changent de rubrique, haut et bas sélectionnent une action. L et R changent de page. Croix valide et rond ferme.

Avec VitaSDK et taiHEN, `make` génère `build/Nostalgia.suprx`. Lance `make test` pour tester le menu sur PC.

## English

A French-language mod menu for [GTA San Andreas on PS Vita 2.1][port]. Toggle invincibility, choose weapons and spawn vehicles.

### Setup

1. Check compatibility in the [latest release][release]. Close GTA and copy `Nostalgia.suprx` to `ur0:tai/`.
2. Back up your active taiHEN `config.txt` and add the lines below. If the section already exists, add only the plugin path.

```text
*GTASA0000
ur0:tai/Nostalgia.suprx
```

3. Restart your Vita and use a separate save slot.

Press **L + Up** to open the menu in the bottom right. Left and right switch tabs, up and down select an action. L and R change pages. Cross confirms and Circle closes the menu.

With VitaSDK and taiHEN installed, run `make` to build `build/Nostalgia.suprx`. Run `make test` to test the menu on your computer.

[port]: https://github.com/TheOfficialFloW/gtasa_vita/releases/tag/v2.1
[release]: https://github.com/polatrk/nostalgia-gtasa-vita/releases/latest
