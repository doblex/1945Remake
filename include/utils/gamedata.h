#ifndef GAMEDATA_H
#define GAMEDATA_H

#include "raylib\raylib.h"

#include "structs\list.h"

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

} Player_t;

typedef struct 
{
    Player_t* player;
    Texture2D atlas;

    Background_t* background;

}Game_t;

#endif //GAMEDATA_H