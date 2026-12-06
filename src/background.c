#include "background.h"

#include <stdlib.h>
#include <stdio.h>
#include "time.h"

#include "raylib\raylib.h"

#include "structs\list.h"

#include "utils\const.h"
#include "utils\texture_utils.h"
#include "utils\tiles.h"

void BackgroundInit(Game_t* game_data_ptr)
{   
    game_data = game_data_ptr;
    game_data->background = (Background_t*)malloc(sizeof(Background_t));

    game_data->background->x = SCREEN_WIDTH / SPRITE_SIZE_32;
    game_data->background->y = SCREEN_HEIGHT / SPRITE_SIZE_32; 

    game_data->background->tile_width = (float)SCREEN_WIDTH / game_data->background->x;
    game_data->background->tile_height = (float)SCREEN_HEIGHT / game_data->background->y;

    game_data->background->offset = 0.0f;
    game_data->background->scroll_speed = 60.0f;

    game_data->background->island_spawn_percent = 15;

    SetRandomSeed(time(NULL));

    list_init(&game_data->background->bg_rows);
    list_init(&game_data->background->islands);

    for(int y = 0; y < game_data->background->y + 1; y++)
    {
        list_t* row_tiles = malloc(sizeof(list_t));
        list_init(row_tiles); 

        for(int x = 0; x < game_data->background->x; x++)
        {
            SpriteID tileSprite = (SpriteID)GetRandomValue(SPRITE_BG_WATER1, SPRITE_BG_WATER2);
            tile_t* tile = malloc(sizeof(tile_t));

            Rectangle draw_pos = (Rectangle){
                        game_data->background->tile_width * x,
                        game_data->background->tile_height * (y - 1),
                        (float)game_data->background->tile_width,
                        (float)game_data->background->tile_height
                    };

            tile_init(tile, game_data->atlas, draw_pos);
            tile_change_texture(tile, sprite_rects[tileSprite], ROTATION_0);

            list_add(row_tiles, tile);
        }

        list_add(&game_data->background->bg_rows, row_tiles);
    }
}

void BackgroundUpdate(float deltatime)
{
    game_data->background->offset += game_data->background->scroll_speed * GetFrameTime();

    if (game_data->background->offset >= game_data->background->tile_height)
    {
        game_data->background->offset -= game_data->background->tile_height;
        list_t* row = (list_t*)list_pop(&game_data->background->bg_rows);
        // Randomize the recycled row
        list_node_t* current = row->head;

        while (current)
        {
           tile_t* tile = (tile_t*)current->value;
       
           SpriteID tileSprite = (SpriteID)GetRandomValue(
               SPRITE_BG_WATER1,
               SPRITE_BG_WATER2
           );
       
           tile_change_texture(tile, sprite_rects[tileSprite], ROTATION_0);
       
           current = current->next;
        }
        list_push(&game_data->background->bg_rows, row);

        current = game_data->background->islands.head;
        while(current)
        {
            list_node_t* next = current->next;
            tile_t* tile = (tile_t*)current->value;
            if(tile->draw_position.y > SCREEN_HEIGHT)
            {
                list_remove(&game_data->background->islands, current);
                puts("ISLAND REMOVED!");
            }
            current = next;
        }

        if(GetRandomValue(1, 100) <= game_data->background->island_spawn_percent)
        {
            puts("ISLAND!");

            tile_t* tile = malloc(sizeof(tile_t));
            float rnd_dimention = (float)GetRandomValue(8, 12)/10;

            Rectangle draw_pos = (Rectangle){
                        GetRandomValue(10, SCREEN_WIDTH - 10),
                        -1,
                        SPRITE_SIZE_64 * rnd_dimention,
                        SPRITE_SIZE_64 * rnd_dimention
                    };

            printf("Rect x:%f y:%f, width: %f, height:%f\n", draw_pos.x, draw_pos.y, draw_pos.width, draw_pos.height);

            SpriteID islandSprite = (SpriteID)GetRandomValue(SPRITE_BG_ISLE1, SPRITE_BG_ISLE3);
            printf("sprite n: %i\n",islandSprite);
            Rotation islandRotation = (Rotation)GetRandomValue(ROTATION_0, ROTATION_315);
            printf("rotation: %f\n",GetRotationDegrees(islandRotation));
            tile_init(tile, game_data->atlas, draw_pos);
            tile_change_texture(tile, sprite_rects[islandSprite], GetRotationDegrees(islandRotation));
            tile_change_movement(tile,(Vector2){0 , 1}, 60);

            list_add(&game_data->background->islands, tile);
        }

    }

    //moving tiles
    for(size_t y = 0; y < game_data->background->y + 1; y++)
    {
        list_t* row_tiles = (list_t*)list_item_at(&game_data->background->bg_rows, y);
        for(size_t x = 0; x < game_data->background->x; x++)
        {
            float new_y = ((float)y - 1.0f) * game_data->background->tile_height + game_data->background->offset;
            float new_x = x * game_data->background->tile_width;
            tile_t* tile = (tile_t*)list_item_at(row_tiles, x);
            tile_tp(tile, (Vector2){new_x,new_y});
        }
    }

    list_node_t* current = game_data->background->islands.head;
    while(current)
    {

        tile_t* tile = (tile_t*)current->value;
        tile_move(tile, deltatime);
        current = current->next;
    }
}

void BackgroundDraw()
{
    for(size_t y = 0; y < game_data->background->y + 1; y++)
    {
        list_t* row_tiles = (list_t*)list_item_at(&game_data->background->bg_rows, y);

        for(size_t x = 0; x < game_data->background->x; x++)
        {
            tile_t* tile = (tile_t*)list_item_at(row_tiles, x);
            tile_draw(tile);
        }
    }

    list_node_t* current = game_data->background->islands.head;
    while(current)
    {
        tile_t* tile = (tile_t*)current->value;
        tile_draw(tile);
        current = current->next;
    }
}

void BackgroundUnload()
{
    for(size_t y = 0; y < game_data->background->y + 1; y++)
    {
        list_t* row_tiles = (list_t*)list_item_at(&game_data->background->bg_rows, y);

        for(size_t x = 0; x < game_data->background->x; x++)
        {
            tile_t* tile = (tile_t*)list_item_at(row_tiles, x);
            free(tile);
        }
        list_destroy(row_tiles);
        free(row_tiles);
    }
    list_destroy(&game_data->background->bg_rows);

    list_node_t* current = game_data->background->islands.head;
    while(current)
    {

        tile_t* tile = (tile_t*)current->value;
        free(tile);
        current = current->next;
    }

    list_destroy(&game_data->background->islands);

    free(game_data->background);
}