#include "sdl2-ttf-light.h"
#include <stdio.h>

int init_ttf(void) {
    if (TTF_Init() == -1) {
        fprintf(stderr, "TTF_Init: %s\n", TTF_GetError());
        return -1;
    }
    return 0;
}

TTF_Font *load_font(const char *path, int font_size) {
    TTF_Font *font = TTF_OpenFont(path, font_size);
    if (font == NULL) {
        fprintf(stderr, "Impossible de charger la police '%s' : %s\n", path, TTF_GetError());
    }
    return font;
}

SDL_Texture *create_text_texture(SDL_Renderer *renderer, TTF_Font *font, const char *text, SDL_Color color) {
    if (renderer == NULL || font == NULL || text == NULL) {
        return NULL;
    }

    SDL_Surface *surface = TTF_RenderUTF8_Blended(font, text, color);
    if (surface == NULL) {
        fprintf(stderr, "Erreur de rendu du texte : %s\n", TTF_GetError());
        return NULL;
    }

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);
    if (texture == NULL) {
        fprintf(stderr, "Erreur de creation de la texture de texte : %s\n", SDL_GetError());
    }
    return texture;
}

void draw_text_centered(SDL_Renderer *renderer, TTF_Font *font, const char *text, int center_x, int y, SDL_Color color) {
    SDL_Texture *texture = create_text_texture(renderer, font, text, color);
    if (texture == NULL) {
        return;
    }

    int w = 0;
    int h = 0;
    if (SDL_QueryTexture(texture, NULL, NULL, &w, &h) == 0) {
        SDL_Rect dst = {center_x - w / 2, y, w, h};
        SDL_RenderCopy(renderer, texture, NULL, &dst);
    }
    SDL_DestroyTexture(texture);
}

void clean_font(TTF_Font *font) {
    if (font != NULL) {
        TTF_CloseFont(font);
    }
}

void quit_ttf(void) {
    TTF_Quit();
}
