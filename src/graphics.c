/**
 * \file graphics.c
 * \brief Fonctions d'affichage et de gestion des textures pour Space Corridor.
 */

#include "graphics.h"
#include <stdio.h>
#include "sdl2-light.h"
#include "sdl2-ttf-light.h"

/**
 * \brief Libère la mémoire associée aux textures et à la police.
 * \param textures Pointeur vers la structure contenant les textures.
 */
void clean_textures(textures_t *textures) {
    clean_texture(textures->background);
    clean_texture(textures->ship);
    clean_texture(textures->meteorite);
    clean_texture(textures->finish_line);
    clean_font(textures->font);
}

/**
 * \brief Initialise les textures et la police utilisées dans le jeu.
 * \param renderer Le renderer SDL.
 * \param textures Pointeur vers la structure à remplir avec les textures chargées.
 */
void init_textures(SDL_Renderer *renderer, textures_t *textures) {
    textures->background = load_image("ressources/space-background.bmp", renderer);
    textures->ship = load_image("ressources/spaceship.bmp", renderer);
    textures->meteorite = load_image("ressources/meteorite.bmp", renderer);
    textures->finish_line = load_image("ressources/finish-line.bmp", renderer);
    textures->font = load_font("ressources/arial.ttf", 14);
}

/**
 * \brief Affiche l'arrière-plan du jeu.
 * \param renderer Le renderer SDL.
 * \param texture La texture de fond à afficher.
 */
void apply_background(SDL_Renderer *renderer, SDL_Texture *texture) {
    if(texture != NULL){
        apply_texture(texture, renderer, 0, 0);
    }
}

/**
 * \brief Affiche un sprite à l'écran.
 * \param renderer Le renderer SDL.
 * \param texture La texture du sprite.
 * \param sprite Pointeur vers la structure du sprite à afficher.
 */
void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite) {
    if (texture != NULL && sprite != NULL) {
        apply_texture(texture, renderer, sprite->x - sprite->w / 2, sprite->y - sprite->h / 2);
    }
}

/**
 * \brief Affiche toutes les météorites (walls) à l'écran.
 * \param renderer Le renderer SDL.
 * \param textures Pointeur vers la structure contenant les textures.
 * \param world Pointeur vers la structure du monde.
 */
void apply_walls(SDL_Renderer *renderer, textures_t *textures, world_t *world) {
    for (int i = 0; i < NB_WALLS; i++) {
        apply_sprite(renderer, textures->meteorite, &world->walls[i]);
    }
}

/**
 * \brief Rafraîchit l'affichage du jeu (fond, sprites, score, temps, etc.).
 * \param renderer Le renderer SDL.
 * \param world Pointeur vers la structure du monde.
 * \param textures Pointeur vers la structure contenant les textures.
 */
void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures) {
    clear_renderer(renderer);
    apply_background(renderer, textures->background);
    for (int i = 0; i < NB_WALLS; i++) {
        apply_sprite(renderer, textures->meteorite, &world->walls[i]);
    }
    apply_sprite(renderer, textures->finish_line, &world->finish_line);
    apply_sprite(renderer, textures->ship, &world->ship);

    char score_text[32];
    sprintf(score_text, "Score: %d", world->score);
    SDL_Color yellow = {255, 255, 0, 255};
    apply_text(renderer, 10, 10, 120, 30, score_text, textures->font, yellow);

    char time_text[32];
    sprintf(time_text, "Temps: %d s", world->time / 10);
    SDL_Color cyan = {0, 255, 255, 255};
    apply_text(renderer, 150, 10, 120, 30, time_text, textures->font, cyan);

    update_screen(renderer);
}
