/**
 * \mainpage
 * # Space Runner
 * Bienvenue sur la documentation du projet Space Runner.
 */

#include <SDL.h>
#include <SDL_ttf.h>
#include "sdl2-light.h"
#include "sdl2-ttf-light.h"
#include "constants.h"
#include "world.h"
#include "graphics.h"

void init(SDL_Window **window, SDL_Renderer **renderer, textures_t *textures, world_t *world) {
    init_sdl(window, renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
    init_ttf();
    init_data(world);
    init_textures(*renderer, textures);
}

void clean(SDL_Window *window, SDL_Renderer *renderer, textures_t *textures, world_t *world) {
    clean_data(world);
    clean_textures(textures);
    clean_sdl(renderer, window);
}

void fade_out(SDL_Renderer *renderer, world_t *world, textures_t *textures) {
    for (int alpha = 0; alpha <= 255; alpha += 15) {
        refresh_graphics(renderer, world, textures);
        SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND); // active la fusion
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, alpha); // couleur des pixels
        SDL_Rect rect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT}; 
        SDL_RenderFillRect(renderer, &rect); 
        update_screen(renderer); // msg de fin
        SDL_Delay(30); // pause
    }
}

int main(int argc, char* args[]) {
    SDL_Event event;
    world_t world;
    textures_t textures;
    SDL_Renderer *renderer;
    SDL_Window *window;

    init(&window, &renderer, &textures, &world);

    Uint32 start_time = SDL_GetTicks();

    while (!is_game_over(&world)) {
        handle_events(&event, &world);
        update_data(&world); //score 
        refresh_graphics(renderer, &world, &textures);
        pause(10);
    }

    if (world.gameover) {
        fade_out(renderer, &world, &textures);

        char final_message[100];
        if (sprites_collide(&world.ship, &world.finish_line)) {
            sprintf(final_message, "GG! Score: %d | Temps: %d s", world.score, SDL_GetTicks() / 1000);
        } else {
            sprintf(final_message, "Big L! Score: %d", world.score);
        }
        SDL_Color color = {255, 0, 0, 255};
        apply_text(renderer, SCREEN_WIDTH / 2 - 100, SCREEN_HEIGHT / 2 - 15, 200, 30, final_message, textures.font, color);
        update_screen(renderer);
        SDL_Delay(3000);
    }

    Uint32 elapsed_time = (SDL_GetTicks() - start_time) / 1000;
    printf("Temps écoulé : %d s\n", elapsed_time);

    clean(window, renderer, &textures, &world);

    return 0;
}