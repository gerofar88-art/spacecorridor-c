/**
 * \mainpage
 * # SpaceCorridor
 * Bienvenue sur la documentation du projet SpaceCorridor.
 */

#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "sdl2-light.h"
#include "sdl2-ttf-light.h"
#include "constants.h"
#include "world.h"
#include "graphics.h"
#include "sound.h"

typedef enum {
    APP_MENU = 0,
    APP_PLAYING,
    APP_PAUSED,
    APP_GAME_OVER
} app_state_t;

static int init(SDL_Window **window, SDL_Renderer **renderer, textures_t *textures, world_t *world) {
    if (init_sdl(window, renderer, SCREEN_WIDTH, SCREEN_HEIGHT) != 0) {
        return -1;
    }
    if (init_ttf() != 0) {
        clean_sdl(*renderer, *window);
        *renderer = NULL;
        *window = NULL;
        return -1;
    }
    init_data(world);
    if (init_textures(*renderer, textures) != 0) {
        quit_ttf();
        clean_sdl(*renderer, *window);
        *renderer = NULL;
        *window = NULL;
        return -1;
    }
    return 0;
}

static void clean(SDL_Window *window, SDL_Renderer *renderer, textures_t *textures) {
    audio_clean();
    clean_textures(textures);
    quit_ttf();
    clean_sdl(renderer, window);
}

static int high_score_path(char *buffer, size_t size) {
    char *dir = SDL_GetPrefPath("gerofar88-art", "SpaceCorridor");
    if (dir == NULL) {
        return -1;
    }
    int written = snprintf(buffer, size, "%shighscore.txt", dir);
    SDL_free(dir);
    if (written < 0 || (size_t)written >= size) {
        return -1;
    }
    return 0;
}

static int load_high_score(void) {
    char path[512];
    if (high_score_path(path, sizeof(path)) != 0) {
        return 0;
    }
    FILE *file = fopen(path, "r");
    if (file == NULL) {
        return 0;
    }
    int score = 0;
    if (fscanf(file, "%d", &score) != 1 || score < 0) {
        score = 0;
    }
    fclose(file);
    return score;
}

static void save_high_score(int score) {
    char path[512];
    if (high_score_path(path, sizeof(path)) != 0) {
        return;
    }
    FILE *file = fopen(path, "w");
    if (file == NULL) {
        return;
    }
    fprintf(file, "%d\n", score);
    fclose(file);
}

static void enter_game(world_t *world, app_state_t *app, double *accumulator) {
    init_data(world);
    *accumulator = 0.0;
    *app = APP_PLAYING;
    audio_play(SOUND_START);
}

static void finish_game(world_t *world, app_state_t *app, Uint32 *game_over_start,
                        int *high_score) {
    *app = APP_GAME_OVER;
    *game_over_start = SDL_GetTicks();
    if (world->score > *high_score) {
        *high_score = world->score;
        save_high_score(*high_score);
    }
    audio_play(world->state == GAME_WON ? SOUND_WIN : SOUND_LOSE);
}

int main(int argc, char *argv[]) {
    (void)argc;
    (void)argv;

    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    textures_t textures = {0};
    world_t world;
    app_state_t app = APP_MENU;
    int running = 1;
    int fullscreen = 0;
    double accumulator = 0.0;
    Uint32 game_over_start = 0;

    srand((unsigned int)time(NULL));
    if (init(&window, &renderer, &textures, &world) != 0) {
        return 1;
    }
    audio_init();
    int high_score = load_high_score();

    const Uint64 frequency = SDL_GetPerformanceFrequency();
    Uint64 last_counter = SDL_GetPerformanceCounter();

    while (running) {
        Uint32 frame_start = SDL_GetTicks();
        SDL_Event event;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
                break;
            }
            if (event.type != SDL_KEYDOWN || event.key.repeat) {
                continue;
            }

            SDL_Keycode key = event.key.keysym.sym;
            if (key == SDLK_F11) {
                fullscreen = !fullscreen;
                SDL_SetWindowFullscreen(window, fullscreen ? SDL_WINDOW_FULLSCREEN_DESKTOP : 0);
                continue;
            }

            switch (app) {
                case APP_MENU:
                    if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                        enter_game(&world, &app, &accumulator);
                    } else if (key == SDLK_ESCAPE) {
                        running = 0;
                    }
                    break;

                case APP_PLAYING:
                    if (key == SDLK_ESCAPE) {
                        running = 0;
                    } else if (key == SDLK_p) {
                        app = APP_PAUSED;
                        audio_play(SOUND_PAUSE);
                    } else if (key == SDLK_r) {
                        enter_game(&world, &app, &accumulator);
                    } else if (key == SDLK_UP) {
                        world_change_speed(&world, 1);
                    } else if (key == SDLK_DOWN) {
                        world_change_speed(&world, -1);
                    }
                    break;

                case APP_PAUSED:
                    if (key == SDLK_p || key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE) {
                        app = APP_PLAYING;
                    } else if (key == SDLK_r) {
                        enter_game(&world, &app, &accumulator);
                    } else if (key == SDLK_ESCAPE) {
                        running = 0;
                    }
                    break;

                case APP_GAME_OVER:
                    if (key == SDLK_RETURN || key == SDLK_KP_ENTER || key == SDLK_SPACE || key == SDLK_r) {
                        enter_game(&world, &app, &accumulator);
                    } else if (key == SDLK_ESCAPE) {
                        running = 0;
                    }
                    break;
            }
        }

        if (!running) {
            break;
        }

        Uint64 now_counter = SDL_GetPerformanceCounter();
        double frame_dt = (double)(now_counter - last_counter) / (double)frequency;
        last_counter = now_counter;
        if (frame_dt < 0.0) {
            frame_dt = 0.0;
        }
        if (frame_dt > 0.1) {
            frame_dt = 0.1;
        }

        if (app == APP_PLAYING) {
            accumulator += frame_dt;
            if (accumulator > 0.1) {
                accumulator = 0.1;
            }

            const Uint8 *keys = SDL_GetKeyboardState(NULL);
            int direction = 0;
            if (keys[SDL_SCANCODE_LEFT]) {
                direction -= 1;
            }
            if (keys[SDL_SCANCODE_RIGHT]) {
                direction += 1;
            }

            while (accumulator >= SIM_STEP && world.state == GAME_RUNNING) {
                move_ship_input(&world, direction, SIM_STEP);
                update_data(&world, SIM_STEP);
                accumulator -= SIM_STEP;
            }

            if (world.state != GAME_RUNNING) {
                finish_game(&world, &app, &game_over_start, &high_score);
            }
        }

        switch (app) {
            case APP_MENU:
                refresh_menu(renderer, &textures, high_score);
                break;
            case APP_PLAYING:
                refresh_graphics(renderer, &world, &textures);
                break;
            case APP_PAUSED:
                refresh_paused(renderer, &world, &textures);
                break;
            case APP_GAME_OVER: {
                Uint32 elapsed = SDL_GetTicks() - game_over_start;
                int alpha = (int)((double)elapsed / 600.0 * 140.0);
                if (alpha > 140) {
                    alpha = 140;
                }
                refresh_game_over(renderer, &world, &textures, alpha, high_score);
                break;
            }
        }

        Uint32 frame_ms = SDL_GetTicks() - frame_start;
        if (frame_ms < 8) {
            SDL_Delay(8 - frame_ms);
        }
    }

    clean(window, renderer, &textures);
    return 0;
}
