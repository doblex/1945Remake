#ifndef TILES_H
#define TILES_H

#include <stdbool.h>

#include "raylib\raylib.h"

#define DIRECTION_UP (Vector2) {0, -1}
#define DIRECTION_DOWN (Vector2) {0, 1}
#define DIRECTION_LEFT (Vector2) {-1, 0}
#define DIRECTION_RIGHT (Vector2) {1, 0}
#define DIRECTION_STATIONARY (Vector2) {0, 0}

typedef struct
{
    Texture2D texture;
    Rectangle texture_coords;
    Rectangle draw_position;

    Rectangle custom_collision;

    Vector2 pivot;
    float rotation;
    Color tint;

    Vector2 movement_direction;
    float movement_speed;

} tile_t;

void tile_init(tile_t* tile, Texture2D texture, Rectangle draw_position);

void tile_add_collision(tile_t* tile, Rectangle custom_collision);

void tile_move(tile_t* tile, float deltatime);

void tile_change_movement(tile_t* tile, Vector2 movement_direction, float movement_speed);

void tile_tp(tile_t* tile, Vector2 position);

void tile_change_texture(tile_t* tile, Rectangle texture_coords, float rotation);

void tile_draw(tile_t* tile);

Rectangle tile_get_collision(tile_t* tile);

bool tile_is_out_of_bounds(tile_t* tile);

Vector2 tile_current_center_pos(tile_t* tile);

#endif //TILES_H