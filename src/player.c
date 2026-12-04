#include "player.h"

#include <stdlib.h>

#include "raylib\raymath.h"

#include "utils\const.h"

void PlayerInit(Texture2D atlas)
{
    player.atlas = atlas;

    player.draw_pos.x = (SCREEN_WIDTH / 2) - (SPRITE_SIZE_64 / 2);
    player.draw_pos.y = SCREEN_HEIGHT - SPRITE_SIZE_64;

    player.draw_pos.width = SPRITE_SIZE_64;
    player.draw_pos.height = SPRITE_SIZE_64;

    player.plane_tile = (tile_t*)malloc(sizeof(tile_t));

    tile_init(player.plane_tile, player.atlas, player.draw_pos);
    player.current_texture = SPRITE_PLAYER1;
    tile_change_texture(player.plane_tile, sprite_rects[player.current_texture], ROTATION_0);
}

void PlayerUpdate(float deltatime)
{
    player.current_texture++;

    if(player.current_texture > SPRITE_PLAYER3)
    {
        player.current_texture = SPRITE_PLAYER1;
    }

    tile_change_texture(player.plane_tile, sprite_rects[player.current_texture], ROTATION_0);

    Vector2 movement = Vector2Zero();
    float speed = 0.f;

    if(IsKeyDown(KEY_W))
    {
        if(player.plane_tile->draw_position.y > 0)
        {
            movement = Vector2Add(movement, DIRECTION_UP);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_S))
    {
        if(player.plane_tile->draw_position.y < SCREEN_HEIGHT - SPRITE_SIZE_64)
        {
            movement = Vector2Add(movement, DIRECTION_DOWN);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_A))
    {
        if(player.plane_tile->draw_position.x > 0)
        {
            movement = Vector2Add(movement, DIRECTION_LEFT);
            speed = 80.f;
        }
    }
    else if(IsKeyDown(KEY_D))
    {
        if(player.plane_tile->draw_position.x < SCREEN_WIDTH - SPRITE_SIZE_64)
        {
            movement = Vector2Add(movement, DIRECTION_RIGHT);
            speed = 80.f;
        }
    }
    else
    {
        if(player.plane_tile->draw_position.y < SCREEN_HEIGHT - SPRITE_SIZE_64)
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

    tile_change_movement(player.plane_tile, movement, speed);
    tile_move(player.plane_tile, deltatime);
}

void PlayerDraw()
{
    tile_draw(player.plane_tile);
}

void PlayerUnload()
{
    free(player.plane_tile);

    player.plane_tile = NULL;
}