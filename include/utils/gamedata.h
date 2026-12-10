#ifndef GAMEDATA_H
#define GAMEDATA_H

#include "raylib\raylib.h"

#include "structs\list.h"

#include "utils\enums.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"

typedef struct
{
    int x;
    int y;

    float tile_width;
    float tile_height;

    list_t bg_rows;

    
    float offset;
    float scroll_speed;
    
    list_t islands;
    float island_spawn_percent;

} Background_t;

typedef struct
{   
    Rectangle draw_pos;

    SpriteID current_texture;

    tile_t* plane_tile;

    int life;

    float fuel;

} Player_t;


typedef struct 
{
    Player_t* player;
    Texture2D atlas;
    Music bg_music;

    list_t* enemies;

    Background_t* background;

    bool game_ended;

}Game_t;

#endif //GAMEDATA_H