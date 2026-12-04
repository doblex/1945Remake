#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "raylib\raylib.h"

#include "structs\list.h"

void BackgroundInit(Texture2D atlas);

void BackgroundUpdate(float deltatime);

void BackgroundDraw();

void BackgroundUnload();


typedef struct
{
    Texture2D atlas;

    int x;
    int y;

    float tile_width;
    float tile_height;

    list_t bg_rows;

    
    float offset;
    float scroll_speed;
    
    list_t islands;
    float island_spawn_percent;

} Background_t ;

static Background_t background;


#endif // BACKGROUND_H