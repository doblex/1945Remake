#ifndef TILES_H
#define TILES_H

#include "raylib\raylib.h"

typedef struct
{
    Texture2D texture;
    Rectangle texture_coords;
    Rectangle draw_position;
    Vector2 pivot;
    float rotation;
    Color tint;

    Vector2 movement_direction;
    float movement_speed;

} tile_t;

void tile_init(tile_t* tile, Texture2D texture, Rectangle draw_position);

void tile_move(tile_t* tile, float deltatime);

void tile_change_movement(tile_t* tile, Vector2 movement_direction, float movement_speed);

void tile_tp(tile_t* tile, Vector2 position);

void tile_change_texture(tile_t* tile, Rectangle texture_coords, float rotation);

void tile_draw(tile_t* tile);

#endif //TILES_H