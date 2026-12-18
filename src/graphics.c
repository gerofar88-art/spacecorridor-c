/**
 * \file graphics.c
 * \brief Fonctions d'affichage et de gestion des textures pour SpaceCorridor.
 */

#include "graphics.h"
#include <stdio.h>
#include <string.h>
#include "sdl2-light.h"
#include "sdl2-ttf-light.h"

typedef struct {
    SDL_Texture *texture;
    char key[64];
} text_cache_t;

static text_cache_t score_cache = {NULL, ""};
static text_cache_t time_cache = {NULL, ""};

static void cache_reset(text_cache_t *cache) {
    if (cache->texture != NULL) {
        SDL_DestroyTexture(cache->texture);
        cache->texture = NULL;
    }
    cache->key[0] = '\0';
}

static void apply_background(SDL_Renderer *renderer, SDL_Texture *texture) {
    if (texture != NULL) {
        apply_texture(texture, renderer, 0, 0);
    }
}

static void apply_sprite(SDL_Renderer *renderer, SDL_Texture *texture, const sprite_t *sprite) {
    if (texture != NULL && sprite != NULL) {
        apply_texture(texture, renderer, sprite->x - sprite->w / 2, sprite->y - sprite->h / 2);
    }
}

static void draw_cached_text(SDL_Renderer *renderer, TTF_Font *font, text_cache_t *cache,
                             const char *text, int x, int y, SDL_Color color) {
    if (renderer == NULL || font == NULL || text == NULL) {
        return;
    }

    if (strcmp(cache->key, text) != 0) {
        cache_reset(cache);
        cache->texture = create_text_texture(renderer, font, text, color);
        if (cache->texture != NULL) {
            snprintf(cache->key, sizeof(cache->key), "%s", text);
        }
    }

    if (cache->texture != NULL) {
        int w = 0;
        int h = 0;
        if (SDL_QueryTexture(cache->texture, NULL, NULL, &w, &h) == 0) {
            SDL_Rect dst = {x, y, w, h};
            SDL_RenderCopy(renderer, cache->texture, NULL, &dst);
        }
    }
}

static void draw_overlay(SDL_Renderer *renderer, int alpha) {
    if (alpha < 0) {
        alpha = 0;
    }
    if (alpha > 255) {
        alpha = 255;
    }
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, (Uint8)alpha);
    SDL_Rect rect = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};
    SDL_RenderFillRect(renderer, &rect);
}

void clean_textures(textures_t *textures) {
    clean_texture(textures->background);
    clean_texture(textures->ship);
    clean_texture(textures->meteorite);
    clean_texture(textures->finish_line);
    clean_font(textures->font);
    clean_font(textures->title_font);
    cache_reset(&score_cache);
    cache_reset(&time_cache);
    SDL_memset(textures, 0, sizeof(*textures));
}

int init_textures(SDL_Renderer *renderer, textures_t *textures) {
    SDL_memset(textures, 0, sizeof(*textures));
    cache_reset(&score_cache);
    cache_reset(&time_cache);

    textures->background = load_image("ressources/space-background.bmp", renderer);
    textures->ship = load_image("ressources/spaceship.bmp", renderer);
    textures->meteorite = load_image("ressources/meteorite.bmp", renderer);
    textures->finish_line = load_image("ressources/finish-line.bmp", renderer);
    textures->font = load_font("ressources/arial.ttf", 14);
    textures->title_font = load_font("ressources/arial.ttf", 28);

    if (textures->background == NULL || textures->ship == NULL || textures->meteorite == NULL ||
        textures->finish_line == NULL || textures->font == NULL || textures->title_font == NULL) {
        fprintf(stderr, "Erreur : ressources manquantes ou invalides dans 'ressources/'.\n");
        clean_textures(textures);
        return -1;
    }
    return 0;
}

static void draw_scene(SDL_Renderer *renderer, world_t *world, textures_t *textures) {
    clear_renderer(renderer);
    apply_background(renderer, textures->background);

    for (int i = 0; i < NB_WALLS; i++) {
        apply_sprite(renderer, textures->meteorite, &world->walls[i]);
    }
    apply_sprite(renderer, textures->finish_line, &world->finish_line);
    apply_sprite(renderer, textures->ship, &world->ship);

    SDL_Color yellow = {255, 255, 0, 255};
    SDL_Color cyan = {0, 255, 255, 255};

    char score_text[32];
    snprintf(score_text, sizeof(score_text), "Score: %d", world->score);
    draw_cached_text(renderer, textures->font, &score_cache, score_text, 10, 10, yellow);

    char time_text[32];
    snprintf(time_text, sizeof(time_text), "Temps: %u s", world->elapsed_ms / 1000);
    draw_cached_text(renderer, textures->font, &time_cache, time_text, 155, 10, cyan);
}

void refresh_graphics(SDL_Renderer *renderer, world_t *world, textures_t *textures) {
    draw_scene(renderer, world, textures);
    update_screen(renderer);
}

void refresh_menu(SDL_Renderer *renderer, textures_t *textures, int high_score) {
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color cyan = {0, 255, 255, 255};
    SDL_Color yellow = {255, 255, 0, 255};
    SDL_Color grey = {200, 200, 200, 255};
    SDL_Color gold = {255, 215, 0, 255};

    clear_renderer(renderer);
    apply_background(renderer, textures->background);

    draw_text_centered(renderer, textures->title_font, "SPACE CORRIDOR", SCREEN_WIDTH / 2, 55, cyan);
    draw_text_centered(renderer, textures->font, "Évitez les météorites", SCREEN_WIDTH / 2, 105, white);
    draw_text_centered(renderer, textures->font, "et atteignez la ligne d'arrivée.", SCREEN_WIDTH / 2, 125, white);
    draw_text_centered(renderer, textures->font, "Gauche / Droite : déplacer", SCREEN_WIDTH / 2, 165, grey);
    draw_text_centered(renderer, textures->font, "Haut / Bas : régler la vitesse", SCREEN_WIDTH / 2, 187, grey);
    draw_text_centered(renderer, textures->font, "P : pause   R : recommencer", SCREEN_WIDTH / 2, 209, grey);
    draw_text_centered(renderer, textures->font, "F11 : plein écran", SCREEN_WIDTH / 2, 231, grey);
    draw_text_centered(renderer, textures->font, "Entrée / Espace : commencer", SCREEN_WIDTH / 2, 272, yellow);

    char record_text[40];
    snprintf(record_text, sizeof(record_text), "Record : %d", high_score);
    draw_text_centered(renderer, textures->font, record_text, SCREEN_WIDTH / 2, 310, gold);
    draw_text_centered(renderer, textures->font, "Échap : quitter", SCREEN_WIDTH / 2, 345, grey);

    sprite_t ship = {SCREEN_WIDTH / 2, 425, SHIP_SIZE, SHIP_SIZE};
    apply_sprite(renderer, textures->ship, &ship);
    update_screen(renderer);
}

void refresh_paused(SDL_Renderer *renderer, world_t *world, textures_t *textures) {
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color yellow = {255, 255, 0, 255};

    draw_scene(renderer, world, textures);
    draw_overlay(renderer, 150);
    draw_text_centered(renderer, textures->title_font, "PAUSE", SCREEN_WIDTH / 2, 160, yellow);
    draw_text_centered(renderer, textures->font, "P / Entrée : reprendre", SCREEN_WIDTH / 2, 220, white);
    draw_text_centered(renderer, textures->font, "R : recommencer", SCREEN_WIDTH / 2, 245, white);
    draw_text_centered(renderer, textures->font, "Échap : quitter", SCREEN_WIDTH / 2, 270, white);
    update_screen(renderer);
}

void refresh_game_over(SDL_Renderer *renderer, world_t *world, textures_t *textures, int overlay_alpha, int high_score) {
    SDL_Color white = {255, 255, 255, 255};
    SDL_Color yellow = {255, 255, 0, 255};
    SDL_Color red = {255, 80, 80, 255};
    SDL_Color gold = {255, 215, 0, 255};

    draw_scene(renderer, world, textures);
    draw_overlay(renderer, overlay_alpha);

    const char *title = (world->state == GAME_WON) ? "GG !" : "Perdu !";
    SDL_Color title_color = (world->state == GAME_WON) ? yellow : red;
    draw_text_centered(renderer, textures->title_font, title, SCREEN_WIDTH / 2, 120, title_color);

    char result_text[64];
    snprintf(result_text, sizeof(result_text), "Score : %d   Temps : %u s", world->score, world->elapsed_ms / 1000);
    draw_text_centered(renderer, textures->font, result_text, SCREEN_WIDTH / 2, 180, white);

    char record_text[40];
    snprintf(record_text, sizeof(record_text), "Record : %d", high_score);
    draw_text_centered(renderer, textures->font, record_text, SCREEN_WIDTH / 2, 210, gold);
    draw_text_centered(renderer, textures->font, "Entrée / R : rejouer", SCREEN_WIDTH / 2, 270, white);
    draw_text_centered(renderer, textures->font, "Échap : quitter", SCREEN_WIDTH / 2, 295, white);
    update_screen(renderer);
}
