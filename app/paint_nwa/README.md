# Paint NWA (Epsilon)

Portage natif de `app/paint/main.py` et de sa configuration `app/paint/config.py` vers une application EADK C++ pour Epsilon.

## Compilation

Prérequis : `arm-none-eabi-gcc`, `arm-none-eabi-g++`, Make et Node.js.

```sh
make clean build
```

Le fichier généré est `target/paint.nwa`. Le workflow GitHub Actions compile automatiquement cette application et publie le fichier comme artefact.

## Commandes

- Flèches : déplacer le curseur.
- OK : action du mode courant.
- Retour arrière : effacer le point sous le curseur ou annuler le début d'une ligne.
- Shift : basculer entre Draw et Erase.
- 4 / 6 : changer de mode.
- Toolbox : ouvrir les réglages.
- Home : quitter.

Les modes Draw, Erase, Line, Fill et Pipette sont disponibles. La configuration Python est transposée en constantes natives (limite de 500 points, pinceau 4–40 px, taille initiale 20 px, couleurs et palettes).
