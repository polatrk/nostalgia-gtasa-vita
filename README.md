# Nostalgia

Menu en français pour [GTA San Andreas sur PS Vita 2.1](https://github.com/TheOfficialFloW/gtasa_vita/releases/tag/v2.1). Il permet d’activer l’invincibilité, de choisir des armes et de faire apparaître des véhicules.

## Installation

1. Vérifie la compatibilité avec la [dernière release](https://github.com/polatrk/nostalgia-gtasa-vita/releases/latest) et copie `Nostalgia.suprx` dans `ur0:tai/`.
2. Sauvegarde le `config.txt` actif de taiHEN et ajoute ces lignes. Si la section existe, ajoute seulement le chemin du plugin.

```text
*GTASA0000
ur0:tai/Nostalgia.suprx
```

3. Redémarre la Vita et lance une partie. Utilise une sauvegarde séparée pour les codes.

**L + Haut** ouvre le menu. Gauche et droite changent de rubrique, haut et bas sélectionnent une action. Croix valide et rond ferme.

## Compilation

Avec VitaSDK et taiHEN, lance `make` pour générer `build/Nostalgia.suprx`. La commande `make test` teste le menu sur PC.
