/**
 * \file world.c
 * \brief Gère la logique du monde du jeu SpaceCorridor.
 */

#include "world.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>

void init_sprite(sprite_t *sprite, int x, int y, int w, int h) {
    sprite->x = x;
    sprite->y = y;
    sprite->w = w;
    sprite->h = h;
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

int sprites_collide(const sprite_t *sp1, const sprite_t *sp2) {
    return abs(sp1->x - sp2->x) <= (sp1->w / 2 + sp2->w / 2) &&
           abs(sp1->y - sp2->y) <= (sp1->h / 2 + sp2->h / 2);
}

static void init_walls(world_t *world) {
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
                if (col == 2 || col == 3) {
                    continue;
                }
                if (meteorite_count >= NB_WALLS) {
                    break;
                }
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

static void update_walls(world_t *world, int pixels) {
    world->frame++;
    for (int i = 0; i < NB_WALLS; i++) {
        world->walls[i].y += pixels;
        if (world->frame % 2 == 0) {
            world->walls[i].x += world->vx[i];
        }

        if (world->walls[i].x - world->walls[i].w / 2 < 0 ||
            world->walls[i].x + world->walls[i].w / 2 > SCREEN_WIDTH) {
            world->vx[i] = -world->vx[i];
        }

        if (world->walls[i].y - world->walls[i].h / 2 > SCREEN_HEIGHT) {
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

void init_data(world_t *world) {
    world->state = GAME_RUNNING;
    world->vy = INITIAL_SPEED;
    world->score = 0;
    world->elapsed_ms = 0;
    world->frame = 0;
    world->distance = 0.0;
    world->ship_accum = 0.0;
    init_sprite(&world->ship, SCREEN_WIDTH / 2, SCREEN_HEIGHT - SHIP_SIZE, SHIP_SIZE, SHIP_SIZE);
    init_sprite(&world->finish_line, SCREEN_WIDTH / 2, -4 * SCREEN_HEIGHT, SCREEN_WIDTH, FINISH_LINE_HEIGHT);
    init_walls(world);
}

int is_game_over(const world_t *world) {
    return world->state != GAME_RUNNING;
}

void update_data(world_t *world, double dt) {
    if (world->state != GAME_RUNNING) {
        return;
    }

    int pixels = (int)llround(world->vy * 100.0 * dt);
    if (pixels < 0) {
        pixels = 0;
    }

    world->elapsed_ms += (unsigned int)llround(dt * 1000.0);
    world->distance += pixels;
    world->score = (int)(world->distance / 2.0);

    world->finish_line.y += pixels;
    if (world->finish_line.y - world->finish_line.h / 2 > SCREEN_HEIGHT) {
        world->finish_line.y = -world->finish_line.h / 2;
    }

    update_walls(world, pixels);
    check_left_limit(&world->ship);
    check_right_limit(&world->ship);

    for (int i = 0; i < NB_WALLS; i++) {
        if (sprites_collide(&world->ship, &world->walls[i])) {
            world->state = GAME_LOST;
            return;
        }
    }

    if (sprites_collide(&world->ship, &world->finish_line)) {
        world->state = GAME_WON;
    }
}

void move_ship_input(world_t *world, int direction, double dt) {
    if (world->state != GAME_RUNNING || direction == 0) {
        world->ship_accum = 0.0;
        return;
    }

    world->ship_accum += direction * SHIP_SPEED * dt;
    int dx = (int)world->ship_accum;
    if (dx != 0) {
        world->ship.x += dx;
        world->ship_accum -= dx;
        check_left_limit(&world->ship);
        check_right_limit(&world->ship);
    }
}

void world_change_speed(world_t *world, int delta) {
    world->vy += delta;
    if (world->vy < MIN_SPEED) {
        world->vy = MIN_SPEED;
    }
    if (world->vy > MAX_SPEED) {
        world->vy = MAX_SPEED;
    }
}
