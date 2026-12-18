/**
 * \file world.h
 * \brief Structures et fonctions principales du jeu SpaceCorridor.
 */

#ifndef WORLD_H
#define WORLD_H

#include "constants.h"

/**
 * \enum game_state_t
 * \brief Etat de la partie en cours.
 */
typedef enum {
    GAME_RUNNING = 0,
    GAME_WON,
    GAME_LOST
} game_state_t;

/**
 * \struct sprite_t
 * \brief Représente un sprite (vaisseau, météorite, etc.).
 */
typedef struct {
    int x, y, w, h;
} sprite_t;

/**
 * \struct world_t
 * \brief Structure principale contenant l'état du jeu.
 */
typedef struct {
    sprite_t ship;
    sprite_t finish_line;
    sprite_t walls[NB_WALLS];
    int vx[NB_WALLS];
    int vy;
    game_state_t state;
    int score;
    unsigned int elapsed_ms;
    unsigned int frame;
    double distance;
    double ship_accum;
} world_t;

/**
 * \brief Initialise les données du jeu.
 * \param world Pointeur vers la structure du monde.
 */
void init_data(world_t *world);

/**
 * \brief Indique si la partie est terminée.
 * \param world Pointeur vers la structure du monde.
 * \return 1 si la partie est finie, 0 sinon.
 */
int is_game_over(const world_t *world);

/**
 * \brief Met à jour la logique du jeu pour un pas de temps donné.
 * \param world Pointeur vers la structure du monde.
 * \param dt Durée du pas en secondes (ex. SIM_STEP).
 */
void update_data(world_t *world, double dt);

/**
 * \brief Déplace le vaisseau selon la direction demandée (-1, 0 ou 1).
 * \param world Pointeur vers la structure du monde.
 * \param direction -1 à gauche, 1 à droite, 0 immobile.
 * \param dt Durée du pas en secondes.
 */
void move_ship_input(world_t *world, int direction, double dt);

/**
 * \brief Modifie la vitesse de défilement en la bornant à [MIN_SPEED, MAX_SPEED].
 * \param world Pointeur vers la structure du monde.
 * \param delta Variation appliquée (ex. +1 ou -1).
 */
void world_change_speed(world_t *world, int delta);

void init_sprite(sprite_t *sprite, int x, int y, int w, int h);
void check_left_limit(sprite_t *ship);
void check_right_limit(sprite_t *ship);
int sprites_collide(const sprite_t *sp1, const sprite_t *sp2);

#endif
