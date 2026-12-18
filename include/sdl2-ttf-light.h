#ifndef __SDL2_TTF_LIGHT__H
#define __SDL2_TTF_LIGHT__H

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>

int init_ttf(void);
TTF_Font *load_font(const char *path, int font_size);
SDL_Texture *create_text_texture(SDL_Renderer *renderer, TTF_Font *font, const char *text, SDL_Color color);
void draw_text_centered(SDL_Renderer *renderer, TTF_Font *font, const char *text, int center_x, int y, SDL_Color color);
void clean_font(TTF_Font *font);
void quit_ttf(void);

#endif
