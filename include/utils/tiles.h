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

/// @brief init a tile struct
/// @param tile the tile to init
/// @param texture the atlas to pick the texture from
/// @param draw_position where the tile is drawn
void tile_init(tile_t* tile, Texture2D texture, Rectangle draw_position);

/// @brief add a custom collision to the tile
/// @param tile the tile where to add the collision
/// @param custom_collision the new collision to add
void tile_add_collision(tile_t* tile, Rectangle custom_collision);

/// @brief move the tile based on the direction setted
/// @param tile the tile to move
/// @param deltatime deltatime of the frame
void tile_move(tile_t* tile, float deltatime);

/// @brief change the movement direction of the tile
/// @param tile tile to change direction
/// @param movement_direction new normalized direction to set
/// @param movement_speed movement speed of the new movement
void tile_change_movement(tile_t* tile, Vector2 movement_direction, float movement_speed);

/// @brief teleport the tile to new pos
/// @param tile the tile to teleport
/// @param position new position
void tile_tp(tile_t* tile, Vector2 position);

/// @brief change the texture of the tile
/// @param tile the tile to change
/// @param texture_coords new atlas coords
/// @param rotation rotation of the tile
void tile_change_texture(tile_t* tile, Rectangle texture_coords, float rotation);

/// @brief call the draw on the tile
/// @param tile the tile to draw
void tile_draw(tile_t* tile);

/// @brief get collision of the tile
/// @param tile the tile to get collision
/// @return get the collision of the tile, if custom_collision is set it is returned isntead;
Rectangle tile_get_collision(tile_t* tile);

/// @brief check if the tile is out of bounds
/// @param tile the tile to check
/// @return return true if out of bounds, false otherwise
bool tile_is_out_of_bounds(tile_t* tile);

/// @brief get the center coords of the tile
/// @param tile tile to get the center
/// @return return the coords of the center
Vector2 tile_current_center_pos(tile_t* tile);

#endif //TILES_H