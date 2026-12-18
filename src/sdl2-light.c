/**
 * \file sdl2-light.c
 * \brief sur-couche de SDL2 pour simplifier son utilisation pour le projet
 * \author Mathieu Constant
 * \version 0.2
 * \date 10 mars 2021
 */

#include "sdl2-light.h"
#include <stdio.h>
#include <stdlib.h>

int init_sdl(SDL_Window **window, SDL_Renderer **renderer, int width, int height) {
    *window = NULL;
    *renderer = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur initialisation de la SDL : %s\n", SDL_GetError());
        return -1;
    }

    *window = SDL_CreateWindow("SpaceCorridor",
                               SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                               width, height,
                               SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (*window == NULL) {
        fprintf(stderr, "Erreur lors de la creation de la fenetre : %s\n", SDL_GetError());
        SDL_Quit();
        return -1;
    }

    *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (*renderer == NULL) {
        *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_SOFTWARE);
    }
    if (*renderer == NULL) {
        fprintf(stderr, "Erreur lors de la creation du renderer : %s\n", SDL_GetError());
        SDL_DestroyWindow(*window);
        *window = NULL;
        SDL_Quit();
        return -1;
    }

    SDL_RenderSetLogicalSize(*renderer, width, height);
    return 0;
}

SDL_Texture *load_image(const char path[], SDL_Renderer *renderer) {
    SDL_Surface *tmp = SDL_LoadBMP(path);
    if (tmp == NULL) {
        fprintf(stderr, "Impossible de charger l'image '%s' : %s\n", path, SDL_GetError());
        return NULL;
    }

    SDL_SetColorKey(tmp, SDL_TRUE, SDL_MapRGB(tmp->format, 255, 0, 255));
    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, tmp);
    SDL_FreeSurface(tmp);
    if (texture == NULL) {
        fprintf(stderr, "Erreur pendant creation de la texture liee a l'image chargee : %s\n", SDL_GetError());
        return NULL;
    }
    return texture;
}

void apply_texture(SDL_Texture *texture, SDL_Renderer *renderer, int x, int y) {
    if (texture == NULL || renderer == NULL) {
        return;
    }

    SDL_Rect dst = {x, y, 0, 0};
    if (SDL_QueryTexture(texture, NULL, NULL, &dst.w, &dst.h) == 0) {
        SDL_RenderCopy(renderer, texture, NULL, &dst);
    }
}

void clean_texture(SDL_Texture *texture) {
    if (texture != NULL) {
        SDL_DestroyTexture(texture);
    }
}

void clear_renderer(SDL_Renderer *renderer) {
    SDL_RenderClear(renderer);
}

void update_screen(SDL_Renderer *renderer) {
    SDL_RenderPresent(renderer);
}

void pause(Uint32 time) {
    SDL_Delay(time);
}

void clean_sdl(SDL_Renderer *renderer, SDL_Window *window) {
    if (renderer != NULL) {
        SDL_DestroyRenderer(renderer);
    }
    if (window != NULL) {
        SDL_DestroyWindow(window);
    }
    SDL_Quit();
}
