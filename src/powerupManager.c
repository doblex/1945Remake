#include "powerupManager.h"

#include <stdlib.h>

void PowerupManagerInit(Game_t* game_data_ptr)
{
    powerupIdx = 0;
    game_data = game_data_ptr;

    list_init(&powerups);
    list_init(&powerups_deactive);


    for(int i = 0; i < POWERUPS_STARTING_POOL; i++)
    {
        powerup_t* powerup = (powerup_t*)malloc(sizeof(powerup_t));
        tile_t* powerup_tile = (tile_t*)malloc(sizeof(tile_t));

        powerup->ID = powerupIdx;

        powerupIdx++;

        tile_init(powerup_tile,game_data->atlas, POS_OUT_OF_BOUNDS);

        powerup->tile = powerup_tile;

        list_add(&powerups_deactive, powerup);
    }
}

void PowerupManagerUpdate(float deltatime)
{
    tile_t* player_tile = game_data->player->plane_tile;

    for(int i = 0; i < list_size(&powerups); i++)
    {
        powerup_t* powerup = (powerup_t*)list_item_at(&powerups, i);
        tile_t* powerup_tile = powerup->tile;

        if(tile_is_out_of_bounds(powerup_tile))
        {
            RemovePowerUp(powerup);
            i--;
        }

        if(CheckCollisionRecs(tile_get_collision(powerup_tile),tile_get_collision(player_tile)))
        {
            switch(powerup->type)
            {
                case POWERUP_HEALTH:
                    game_data->player->life + 1 <= PLAYER_MAX_LIFE ? game_data->player->life++ : PLAYER_MAX_LIFE;
                    break;

                default:
                    break;
            }

            RemovePowerUp(powerup);
            i--;
        }

        tile_move(powerup_tile, deltatime);
    }
}

void PowerupManagerDraw()
{
    for(int i = 0; i < list_size(&powerups); i++)
    {
        powerup_t* powerup = (powerup_t*)list_item_at(&powerups, i);
        tile_t* powerup_tile = powerup->tile;

        tile_draw(powerup_tile);
    }
}

void PowerupManagerUnload()
{
    for(int i = 0; i < list_size(&powerups); i++)
    {
        powerup_t* powerup = (powerup_t*)list_item_at(&powerups, i);
        tile_t* powerup_tile = powerup->tile;

        powerup->tile = NULL;

        free(powerup_tile);
        free(powerup);
    }

    list_destroy(&powerups);

    for(int i = 0; i < list_size(&powerups_deactive); i++)
    {
        powerup_t* powerup = (powerup_t*)list_item_at(&powerups_deactive, i);
        tile_t* powerup_tile = powerup->tile;

        powerup->tile = NULL;

        free(powerup_tile);
        free(powerup);
    }

    list_destroy(&powerups_deactive);

    game_data = NULL;
}

void TrySpawnPowerUp(Vector2 pos)
{
    int roll = GetRandomValue(1, 100);

    if(roll > 10) return;

    powerup_t* powerup = NULL;
    tile_t* powerup_tile = NULL;

    if(list_size(&powerups_deactive) > 0)
    {
        powerup = (powerup_t*) list_pop(&powerups_deactive);
        powerup_tile = powerup->tile;
    }
    else
    {
        powerup = (powerup_t*)malloc(sizeof(powerup_t));
        powerup_tile = (tile_t*)malloc(sizeof(tile_t));

        powerup->ID = powerupIdx;

        powerupIdx++;
    }

    powerup_type type =(powerup_type)GetRandomValue(0, POWERUP_COUNT - 1);
    Rectangle dimensions = sprite_rects[powerup_sprites[type]];

    tile_init(powerup_tile, game_data->atlas, GetRectangleFromVector2(pos, dimensions.width, dimensions.height));
    tile_change_texture(powerup_tile, dimensions, ROTATION_0);
    tile_change_movement(powerup_tile, DIRECTION_DOWN, 60);

    powerup->type = type;

    list_add(&powerups, powerup);
}

void RemovePowerUp(powerup_t* powerup)
{
    list_remove_item(&powerups, powerup, Equal_powerup);
    list_add(&powerups_deactive, powerup);
}

bool Equal_powerup(void* p1, void* p2)
{
    powerup_t* v1 = (powerup_t*)p1;
    powerup_t* v2 = (powerup_t*)p2;

    return v1->ID == v2->ID;
}
