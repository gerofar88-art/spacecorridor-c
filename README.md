# SpaceCorridor — C / SDL2

Jeu d'arcade en **C** avec **SDL2** : pilotez un vaisseau spatial, évitez les météorites et atteignez la ligne d'arrivée pour obtenir le meilleur score.

Projet de synthèse de L1 Informatique (Université de Lorraine, 2025), développé seul.

## Fonctionnalités

- Menu de démarrage, pause, rejouer et écran de fin (victoire / défaite).
- Score et chronomètre affichés en temps réel ; score calculé à partir de la distance parcourue (indépendant de la fréquence d'images).
- Contrôle de la vitesse borné entre `MIN_SPEED` et `MAX_SPEED`.
- Météorites en mouvement vertical et horizontal avec rebond sur les bords et recyclage en haut de l'écran.
- Meilleur score sauvegardé automatiquement entre les parties.
- Effets sonores générés par le programme (aucun fichier audio requis) ; le jeu fonctionne aussi sans périphérique audio.
- Fenêtre redimensionnable et mode plein écran (`F11`).
- Documentation Doxygen dans les commentaires des sources.

## Commandes

| Touche | Action |
|---|---|
| `Entrée` / `Espace` | Commencer / rejouer |
| `←` / `→` | Déplacer le vaisseau (maintien possible) |
| `↑` / `↓` | Augmenter / diminuer la vitesse |
| `P` | Pause / reprendre |
| `R` | Recommencer la partie |
| `F11` | Basculer en plein écran |
| `Échap` | Quitter |

## Structure

```
include/            # En-têtes (world.h, graphics.h, constants.h, sound.h, surcouches SDL)
src/
├── main.c          # Point d'entrée, machine à états, boucle à pas fixe
├── world.c         # Logique : déplacements, collisions, score, vitesse
├── graphics.c      # Affichage : scène, HUD, menu, pause, écran de fin
├── sound.c         # Génération des effets sonores (SDL audio)
├── sdl2-light.c    # Couche légère autour de SDL2
└── sdl2-ttf-light.c # Gestion des textes avec SDL2_ttf
tests/
└── test_world.c    # Tests unitaires de la logique (sans SDL)
ressources/         # Images et police
Makefile
```

## Compiler, tester et lancer

Prérequis : `gcc`, `make`, bibliothèques de développement **SDL2** et **SDL2_ttf** (`sdl2-config` disponible).

Sous Linux ou WSL :

```bash
sudo apt install build-essential libsdl2-dev libsdl2-ttf-dev
make
make test
./spacecorridor
```

Lancer le jeu depuis la racine du projet pour que le dossier `ressources/` soit trouvé.

Le meilleur score est enregistré dans le dossier de préférences de l'utilisateur (`SDL_GetPrefPath`, sous-dossier `SpaceCorridor/highscore.txt`).

## Auteur

Projet universitaire — Licence Informatique, Université de Lorraine (FST Nancy), 2025.

## Licence

[MIT](LICENSE)
