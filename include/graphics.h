#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include "world.h"

typedef struct {
    SDL_Texture *background;
    SDL_Texture *ship;
    SDL_Texture *meteorite;
    SDL_Texture *finish_line;
    TTF_Font *font;
    TTF_Font *title_font;
} textures_t;

int init_textures(SDL_Renderer *renderer, textures_t *textures);
void clean_textures(textures_t *textures);

void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures);
void refresh_menu(SDL_Renderer *renderer, textures_t *textures, int high_score);
void refresh_paused(SDL_Renderer *renderer, world_t *world, textures_t *textures);
void refresh_game_over(SDL_Renderer *renderer, world_t *world, textures_t *textures, int overlay_alpha, int high_score);

#endif
