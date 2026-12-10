#include "player.h"

#include <stdlib.h>

#include "raylib\raymath.h"

#include "ProjectileManager.h"

#include "utils\const.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"


void PlayerInit(Game_t* game_data_ptr)
{
    game_data = game_data_ptr;
    game_data->player = (Player_t*)malloc(sizeof(Player_t));

    game_data->player->life = PLAYER_MAX_LIFE;
    game_data->player->fuel = PLAYER_MAX_FUEL;

    game_data->player->draw_pos.x = (SCREEN_WIDTH / 2) - (SPRITE_SIZE_64 / 2);
    game_data->player->draw_pos.y = SCREEN_PLAYABLE_HEIGHT - SPRITE_SIZE_64;

    game_data->player->draw_pos.width = SPRITE_SIZE_64;
    game_data->player->draw_pos.height = SPRITE_SIZE_64;

    game_data->player->plane_tile = (tile_t*)malloc(sizeof(tile_t));

    tile_init(game_data->player->plane_tile, game_data->atlas, game_data->player->draw_pos);
    game_data->player->current_texture = SPRITE_PLAYER1;
    tile_change_texture(game_data->player->plane_tile, sprite_rects[game_data->player->current_texture], ROTATION_0);

    tile_add_collision(game_data->player->plane_tile, (Rectangle){19, 11, 28, 40});

    shootingTimer = 0;
}

void PlayerUpdate(float deltatime)
{
    game_data->player->fuel -= deltatime;

    if(game_data->player->fuel <= 0)
    {
        game_data->game_ended;
        return;
    }

    game_data->player->current_texture++;

    if(game_data->player->current_texture > SPRITE_PLAYER3)
    {
        game_data->player->current_texture = SPRITE_PLAYER1;
    }

    tile_change_texture(game_data->player->plane_tile, sprite_rects[game_data->player->current_texture], ROTATION_0);

    Vector2 movement = Vector2Zero();
    float speed = 0.f;

    if(immunity_frames <= 0)
    {
        if(IsKeyDown(KEY_W))
        {
            if(game_data->player->plane_tile->draw_position.y > 0)
            {
                movement = Vector2Add(movement, DIRECTION_UP);
                speed = 120.f;
            }
        }
        else if(IsKeyDown(KEY_S))
        {
            if(game_data->player->plane_tile->draw_position.y < SCREEN_PLAYABLE_HEIGHT - SPRITE_SIZE_64)
            {
                movement = Vector2Add(movement, DIRECTION_DOWN);
                speed = 120.f;
            }
        }
        else if(IsKeyDown(KEY_A))
        {
            if(game_data->player->plane_tile->draw_position.x > 0)
            {
                movement = Vector2Add(movement, DIRECTION_LEFT);
                speed = 200.f;
            }
        }
        else if(IsKeyDown(KEY_D))
        {
            if(game_data->player->plane_tile->draw_position.x < SCREEN_WIDTH - SPRITE_SIZE_64)
            {
                movement = Vector2Add(movement, DIRECTION_RIGHT);
                speed = 200.f;
            }
        }
        else
        {
            if(game_data->player->plane_tile->draw_position.y < SCREEN_PLAYABLE_HEIGHT - SPRITE_SIZE_64)
            {
                movement = Vector2Add(movement, DIRECTION_DOWN);
                speed = 80.f;
            }
            else
            {
                movement = Vector2Zero();
                speed = 0.f;
            }
        }
    }
    else
    {
        immunity_frames -= deltatime;
        if(plane_drawn_last_frame) tile_change_texture(game_data->player->plane_tile, sprite_rects[SPRITE_NONE], ROTATION_0);

        plane_drawn_last_frame = !plane_drawn_last_frame;
    }

    

    tile_change_movement(game_data->player->plane_tile, movement, speed);
    tile_move(game_data->player->plane_tile, deltatime);
    game_data->player->draw_pos = game_data->player->plane_tile->draw_position;

    shootingTimer -= deltatime;

    if(IsKeyDown(KEY_SPACE) && shootingTimer <= 0)
    {
        shootingTimer = 0.2f;

        float projectile_width = 8;
        const int projectileCount = 4;

        const float center = game_data->player->draw_pos.x + (game_data->player->draw_pos.width / 4);
        
        for(int i = 0; i < projectileCount; i++)
        {
            Vector2 spawnPos;

            spawnPos.x = center + (i - (projectileCount - 1) / 2.0f) * projectile_width;

            spawnPos.y = game_data->player->draw_pos.y - (i == 0 || i == 3 ? 2 : 5);

            AddNewProjectile(PROJECTILE_PLAYER_BASE, spawnPos, DIRECTION_UP);
        }
    }
}

void PlayerDraw()
{
    //tile_draw_collision(game_data->player->plane_tile);
    tile_draw(game_data->player->plane_tile);
}

void PlayerUnload()
{
    free(game_data->player->plane_tile);

    game_data->player->plane_tile = NULL;

    free(game_data->player);
}

void PlayerDamage(int damage)
{
    if(immunity_frames > 0) return;

    game_data->player->life -= damage;

    immunity_frames = 3;

    if(game_data->player->life <= 0)
    {
        game_data->game_ended = true;
    }
}