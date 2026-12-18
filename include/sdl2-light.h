/**
 * \file sdl2-light.h
 * \brief en-tête du module correspondant à une sur-couche de SDL2 pour simplifier son utilisation pour le projet
 * \author Mathieu Constant
 * \version 0.2
 * \date 10 mars 2021
 */

#ifndef __SDL2_LIGHT__H__
#define __SDL2_LIGHT__H__

#include <SDL2/SDL.h>

/**
 * \brief Nettoie le renderer et la fenêtre du jeu en mémoire.
 */
void clean_sdl(SDL_Renderer *renderer, SDL_Window *window);

/**
 * \brief Charge une image BMP et renvoie la texture correspondante.
 * La couleur RGB (255, 0, 255) est rendue transparente.
 * \return La texture, ou NULL si le chargement a échoué.
 */
SDL_Texture *load_image(const char path[], SDL_Renderer *renderer);

/**
 * \brief Initialise SDL, crée la fenêtre et le renderer.
 * \return 0 en cas de succès, -1 en cas d'erreur.
 */
int init_sdl(SDL_Window **window, SDL_Renderer **renderer, int width, int height);

void clean_texture(SDL_Texture *texture);
void apply_texture(SDL_Texture *texture, SDL_Renderer *renderer, int x, int y);
void clear_renderer(SDL_Renderer *renderer);
void update_screen(SDL_Renderer *renderer);
void pause(Uint32 time);

#endif
