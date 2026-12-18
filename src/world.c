/**
 * \file world.c
 * \brief Gère la logique du monde du jeu Space Runner.
 */

#include "world.h"
#include <stdlib.h>
#include <stdio.h>
#include <SDL.h>

void init_sprite(sprite_t *sprite, int x, int y, int w, int h) {
    sprite->x = x;
    sprite->y = y;
    sprite->w = w;
    sprite->h = h;
}

void print_sprite(sprite_t *sprite) {
    printf("Sprite Info:\n");
    printf("Position: (%d, %d)\n", sprite->x, sprite->y);
    printf("Dimensions: largeur = %d, hauteur = %d\n", sprite->w, sprite->h);
}

void check_left_limit(sprite_t *ship) {
    if (ship->x - ship->w / 2 < 0) {
        ship->x = ship->w / 2;
    }
}

void check_right_limit(sprite_t *ship) {
    if (ship->x + ship->w / 2 > SCREEN_WIDTH) {
        ship->x = SCREEN_WIDTH - ship->w / 2;
    }
}

int sprites_collide(sprite_t *sp1, sprite_t *sp2) {
    if (abs(sp1->x - sp2->x) <= (sp1->w / 2 + sp2->w / 2) &&
        abs(sp1->y - sp2->y) <= (sp1->h / 2 + sp2->h / 2)) {
        return 1;
    }
    return 0;
}

void handle_sprites_collision(sprite_t *sp1, sprite_t *sp2, world_t *world) {
    if (sprites_collide(sp1, sp2)) {
        if (sp2 == &world->finish_line) {
            world->gameover = 1;
        } else {
            world->gameover = 1;
        }
    }
}

void init_walls(world_t *world) {
    const int COLS = 6;
    const int ROWS = 5;
    const int SPACING_X = 45;
    const int SPACING_Y = 60;
    const int START_X = 25;
    const int START_Y = -200;
    int meteorite_count = 0;
    for (int group = 0; group < 2; group++) {
        for (int row = 0; row < ROWS; row++) {
            for (int col = 0; col < COLS; col++) {
                if (col == 2 || col == 3) continue;
                if (meteorite_count < NB_WALLS) {
                    int x = START_X + (col * SPACING_X);
                    int y = START_Y - (group * (ROWS * SPACING_Y + 100)) - (row * SPACING_Y);
                    init_sprite(&world->walls[meteorite_count], x, y, METEORITE_SIZE, METEORITE_SIZE);
                    if (rand() % 4 == 0) {
                        world->vx[meteorite_count] = (rand() % 2 == 0) ? 1 : -1;
                    } else {
                        world->vx[meteorite_count] = 0;
                    }
                    meteorite_count++;
                }
            }
        }
    }
}

void update_walls(world_t *world) {
    static int frame = 0;
    frame++;
    for (int i = 0; i < NB_WALLS; i++) {
        world->walls[i].y += world->vy;
        if (frame % 2 == 0) {
            world->walls[i].x += world->vx[i];
        }

        if (world->walls[i].x - world->walls[i].w/2 < 0 || world->walls[i].x + world->walls[i].w/2 > SCREEN_WIDTH) {
            world->vx[i] = -world->vx[i];
        }

        if (world->walls[i].y - world->walls[i].h/2 > SCREEN_HEIGHT) {
            int highest_y = world->walls[0].y;
            for (int j = 1; j < NB_WALLS; j++) {
                if (world->walls[j].y < highest_y) {
                    highest_y = world->walls[j].y;
                }
            }
            world->walls[i].y = highest_y - 50;
        }
    }
}

/**
 * \brief Initialise les données du jeu.
 * \param world Pointeur vers la structure du monde.
 */
void init_data(world_t *world) {
    world->gameover = 0;
    world->vy = INITIAL_SPEED + 1;
    world->score = 0; 
    world->time = 0;
    init_sprite(&world->ship, SCREEN_WIDTH/2, SCREEN_HEIGHT - SHIP_SIZE, SHIP_SIZE, SHIP_SIZE);
    init_sprite(&world->finish_line, SCREEN_WIDTH/2, -4 * SCREEN_HEIGHT, SCREEN_WIDTH, FINISH_LINE_HEIGHT);
    init_walls(world);
}

void clean_data(world_t *world) {
}

int is_game_over(world_t *world) {
    return world->gameover;
}

void update_data(world_t *world) {
    static Uint32 last_time = 0;
    Uint32 now = SDL_GetTicks();

    world->finish_line.y += world->vy;
    if (world->finish_line.y - world->finish_line.h / 2 > SCREEN_HEIGHT) {
        world->finish_line.y = -world->finish_line.h / 2;
    }
    update_walls(world);
    check_left_limit(&world->ship);
    check_right_limit(&world->ship);
    for (int i = 0; i < NB_WALLS; i++) {
        handle_sprites_collision(&world->ship, &world->walls[i], world);
    }
    handle_sprites_collision(&world->ship, &world->finish_line, world);

    world->score++; 

    //  100 ms
    if (now > last_time + 100) {
        world->time++;
        last_time = now;
    }
}

void handle_events(SDL_Event *event, world_t *world) {
    while (SDL_PollEvent(event)) {
        if (event->type == SDL_QUIT) {
            world->gameover = 1;
        }
        if (event->type == SDL_KEYDOWN) {
            if (event->key.keysym.sym == SDLK_LEFT) {
                printf("déplacement vers la gauche\n");
                world->ship.x -= MOVING_STEP;
                check_left_limit(&world->ship);
            }
            if (event->key.keysym.sym == SDLK_RIGHT) {
                printf("déplacement vers la droite\n");
                world->ship.x += MOVING_STEP;
                check_right_limit(&world->ship);
            }
            if (event->key.keysym.sym == SDLK_UP) {
                world->vy += 1;
            }
            if (event->key.keysym.sym == SDLK_DOWN) {
                if (world->vy > 1) {
                    world->vy -= 1;
                }
            }
            if (event->key.keysym.sym == SDLK_ESCAPE) {
                world->gameover = 1;
            }
        }
    }
}