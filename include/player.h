#ifndef PLAYER_H
#define PLAYER_H

#include "raylib\raylib.h"

#include "utils\tiles.h"
#include "utils\texture_utils.h"

void PlayerInit(Texture2D atlas);

void PlayerUpdate(float deltatime);

void PlayerDraw();

void PlayerUnload();

typedef struct
{   
    Texture2D atlas;

    Rectangle draw_pos;

    SpriteID current_texture;

    tile_t* plane_tile;

    float plane_speed;

} Player_t;

static Player_t player;

#endif //PLAYER_H