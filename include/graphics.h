#ifndef GRAPHICS_H
#define GRAPHICS_H

#include <SDL.h>
#include <SDL_ttf.h>
#include "world.h"

typedef struct {
    SDL_Texture* background;
    SDL_Texture* ship;
    SDL_Texture* meteorite;
    SDL_Texture* finish_line;
    TTF_Font* font;
} textures_t;

void init_textures(SDL_Renderer *renderer, textures_t *textures);
void clean_textures(textures_t *textures);
void apply_background(SDL_Renderer *renderer, SDL_Texture *texture);
void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, sprite_t *sprite);
void apply_walls(SDL_Renderer *renderer, textures_t *textures, world_t *world);
void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures);
void apply_text(SDL_Renderer *renderer, int x, int y, int w, int h, const char *text, TTF_Font *font, SDL_Color color);

#endif