#include "player.h"

#include <stdlib.h>

#include "raylib\raymath.h"

#include "utils\const.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"

void PlayerInit(Game_t* game_data_ptr)
{
    game_data = game_data_ptr;
    game_data->player = (Player_t*)malloc(sizeof(Player_t));

    game_data->player->draw_pos.x = (SCREEN_WIDTH / 2) - (SPRITE_SIZE_64 / 2);
    game_data->player->draw_pos.y = SCREEN_HEIGHT - SPRITE_SIZE_64;

    game_data->player->draw_pos.width = SPRITE_SIZE_64;
    game_data->player->draw_pos.height = SPRITE_SIZE_64;

    game_data->player->plane_tile = (tile_t*)malloc(sizeof(tile_t));

    tile_init(game_data->player->plane_tile, game_data->atlas, game_data->player->draw_pos);
    game_data->player->current_texture = SPRITE_PLAYER1;
    tile_change_texture(game_data->player->plane_tile, sprite_rects[game_data->player->current_texture], ROTATION_0);
}

void PlayerUpdate(float deltatime)
{
    game_data->player->current_texture++;

    if(game_data->player->current_texture > SPRITE_PLAYER3)
    {
        game_data->player->current_texture = SPRITE_PLAYER1;
    }

    tile_change_texture(game_data->player->plane_tile, sprite_rects[game_data->player->current_texture], ROTATION_0);

    Vector2 movement = Vector2Zero();
    float speed = 0.f;

    if(IsKeyDown(KEY_W))
    {
        if(game_data->player->plane_tile->draw_position.y > 0)
        {
            movement = Vector2Add(movement, DIRECTION_UP);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_S))
    {
        if(game_data->player->plane_tile->draw_position.y < SCREEN_HEIGHT - SPRITE_SIZE_64)
        {
            movement = Vector2Add(movement, DIRECTION_DOWN);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_A))
    {
        if(game_data->player->plane_tile->draw_position.x > 0)
        {
            movement = Vector2Add(movement, DIRECTION_LEFT);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_D))
    {
        if(game_data->player->plane_tile->draw_position.x < SCREEN_WIDTH - SPRITE_SIZE_64)
        {
            movement = Vector2Add(movement, DIRECTION_RIGHT);
            speed = 80.f;
        }
    }
    else
    {
        if(game_data->player->plane_tile->draw_position.y < SCREEN_HEIGHT - SPRITE_SIZE_64)
        {
            movement = Vector2Add(movement, DIRECTION_DOWN);
            speed = 40.f;
        }
        else
        {
            movement = Vector2Zero();
            speed = 0.f;
        }
    }

    tile_change_movement(game_data->player->plane_tile, movement, speed);
    tile_move(game_data->player->plane_tile, deltatime);
    game_data->player->draw_pos = game_data->player->plane_tile->draw_position;
}

void PlayerDraw()
{
    tile_draw(game_data->player->plane_tile);
}

void PlayerUnload()
{
    free(game_data->player->plane_tile);

    game_data->player->plane_tile = NULL;

    free(game_data->player);
}