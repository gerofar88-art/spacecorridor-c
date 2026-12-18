#include "world.h"
#include <assert.h>
#include <math.h>
#include <stdio.h>

static void test_limits(void) {
    sprite_t ship;
    init_sprite(&ship, 150, 448, SHIP_SIZE, SHIP_SIZE);
    ship.x = -50;
    check_left_limit(&ship);
    assert(ship.x == SHIP_SIZE / 2);
    ship.x = SCREEN_WIDTH + 50;
    check_right_limit(&ship);
    assert(ship.x == SCREEN_WIDTH - SHIP_SIZE / 2);
}

static void test_collision(void) {
    sprite_t a = {100, 100, 32, 32};
    sprite_t b = {110, 110, 32, 32};
    sprite_t c = {300, 300, 32, 32};
    assert(sprites_collide(&a, &b));
    assert(!sprites_collide(&a, &c));
}

static void test_speed_is_bounded(void) {
    world_t world;
    init_data(&world);
    assert(world.vy == INITIAL_SPEED);
    for (int i = 0; i < 100; i++) {
        world_change_speed(&world, 1);
    }
    assert(world.vy == MAX_SPEED);
    for (int i = 0; i < 100; i++) {
        world_change_speed(&world, -1);
    }
    assert(world.vy == MIN_SPEED);
}

static void test_update_and_time(void) {
    world_t world;
    init_data(&world);
    int start_y = world.finish_line.y;
    for (int i = 0; i < 100; i++) {
        update_data(&world, SIM_STEP);
    }
    assert(world.elapsed_ms == 1000);
    assert(world.score > 0);
    assert(world.finish_line.y > start_y);
    assert(world.state == GAME_RUNNING);
}

static void test_win(void) {
    world_t world;
    init_data(&world);
    world.finish_line.y = world.ship.y;
    update_data(&world, SIM_STEP);
    assert(world.state == GAME_WON);
    assert(is_game_over(&world));
    int score = world.score;
    update_data(&world, SIM_STEP);
    assert(world.score == score);
}

static void test_loss_has_priority_over_win(void) {
    world_t world;
    init_data(&world);
    world.finish_line.y = world.ship.y;
    world.walls[0] = world.ship;
    update_data(&world, SIM_STEP);
    assert(world.state == GAME_LOST);
}

static void test_wall_wrap(void) {
    world_t world;
    init_data(&world);
    int i = 0;
    int highest = world.walls[1].y;
    for (int j = 1; j < NB_WALLS; j++) {
        if (world.walls[j].y < highest) {
            highest = world.walls[j].y;
        }
    }
    world.walls[i].y = SCREEN_HEIGHT + 100;
    update_data(&world, SIM_STEP);
    assert(world.walls[i].y <= highest);
}

static void test_ship_input(void) {
    world_t world;
    init_data(&world);
    int start_x = world.ship.x;
    for (int i = 0; i < 100; i++) {
        move_ship_input(&world, 1, SIM_STEP);
    }
    assert(world.ship.x > start_x);
    for (int i = 0; i < 1000; i++) {
        move_ship_input(&world, 1, SIM_STEP);
    }
    assert(world.ship.x == SCREEN_WIDTH - SHIP_SIZE / 2);
}

int main(void) {
    test_limits();
    test_collision();
    test_speed_is_bounded();
    test_update_and_time();
    test_win();
    test_loss_has_priority_over_win();
    test_wall_wrap();
    test_ship_input();
    printf("Tous les tests de world.c sont passes.\n");
    return 0;
}
