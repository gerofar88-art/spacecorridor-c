/**
 * \file world.h
 * \brief Structures et fonctions principales du jeu Space Corridor.
 */

#ifndef WORLD_H
#define WORLD_H

#include "constants.h"
#include <SDL.h>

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
    int gameover;
    int score;
    int time;
} world_t;

/**
 * \brief Initialise les données du jeu.
 * \param world Pointeur vers la structure du monde.
 */
void init_data(world_t *world);

/**
 * \brief Nettoie les données du jeu.
 * \param world Pointeur vers la structure du monde.
 */
void clean_data(world_t *world);

/**
 * \brief Vérifie si la partie est terminée.
 * \param world Pointeur vers la structure du monde.
 * \return 1 si game over, 0 sinon.
 */
int is_game_over(world_t *world);

/**
 * \brief Met à jour les données du jeu.
 * \param world Pointeur vers la structure du monde.
 */
void update_data(world_t *world);

void handle_events(SDL_Event *event, world_t *world);
void init_sprite(sprite_t *sprite, int x, int y, int w, int h);
void check_left_limit(sprite_t *ship);
void check_right_limit(sprite_t *ship);
int sprites_collide(sprite_t *sp1, sprite_t *sp2);
void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2, world_t *world);
void init_walls(world_t *world);
void update_walls(world_t *world);

#endif