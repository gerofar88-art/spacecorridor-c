# SpaceCorridor — C / SDL2

Jeu d'arcade en **C** avec **SDL2** : pilotez un vaisseau spatial, évitez les météorites et atteignez la ligne d'arrivée pour obtenir le meilleur score.

Projet de synthèse de L1 Informatique (Université de Lorraine, 2025), développé seul.

## Fonctionnalités

- Déplacement du vaisseau vers la gauche et la droite avec les flèches.
- Contrôle de la vitesse du jeu avec les flèches haut et bas.
- Météorites en mouvement vertical et horizontal avec rebond sur les bords.
- Score et chronomètre affichés en temps réel.
- Effet de fondu (*fade out*) à la fin de la partie.
- Message de fin personnalisé selon la victoire ou la défaite.
- Documentation technique générée avec Doxygen.

## Structure

```
include/          # En-têtes (world.h, graphics.h, constants.h, wrappers SDL)
src/
├── main.c        # Point d'entrée et boucle principale
├── world.c       # Logique du jeu : déplacements, collisions, score
├── graphics.c    # Affichage : sprites, fond, score, textes
├── sdl2-light.c  # Couche légère autour de SDL2
└── sdl2-ttf-light.c # Gestion des polices avec SDL2_ttf
ressources/       # Images et police
Makefile          # Compilation Linux / WSL
```

## Compiler et lancer

Prérequis : `gcc`, `make`, bibliothèques de développement **SDL2** et **SDL2_ttf** (`sdl2-config` disponible).

Sous Linux ou WSL :

```bash
sudo apt install build-essential libsdl2-dev libsdl2-ttf-dev
make
./spacecorridor
```

Lancer le jeu depuis la racine du projet pour que le dossier `ressources/` soit trouvé.

## Auteur

Projet universitaire — Licence Informatique, Université de Lorraine (FST Nancy), 2025.

## Licence

[MIT](LICENSE)
