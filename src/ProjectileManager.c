#include "ProjectileManager.h"

#include <stdlib.h>

#include "player.h"
#include "enemyManager.h"

#include "raylib\raylib.h"

#include "utils\const.h"

void ProjectileManagerInit(Game_t* game_data_ptr)
{
    projectileIdx = 0;
    game_data = game_data_ptr; 
    projectileManager = (Projectile_manager_t*)malloc(sizeof(Projectile_manager_t));

    list_init(&projectileManager->active_pool);
    list_init(&projectileManager->deactive_pool);

    for(int i = 0; i < PROJECTILE_STARTING_POOL; i++)
    {
        Projectile_data_t* projectile = (Projectile_data_t*)malloc(sizeof(Projectile_data_t));
        tile_t* projectile_tile = (tile_t*)malloc(sizeof(tile_t));

        projectile->ID = projectileIdx;

        projectileIdx++;

        tile_init(projectile_tile,game_data->atlas, POS_OUT_OF_BOUNDS);

        projectile->projectile_tile = projectile_tile;

        list_add(&projectileManager->deactive_pool, projectile);
    }

    TraceLog(LOG_INFO, "Loaded deactive projectile: %i", PROJECTILE_STARTING_POOL);
}

void ProjectileManagerUpdate(float deltatime)
{
    for(int i = 0; i < list_size(&projectileManager->active_pool); i++)
    {
        Projectile_data_t* projectile = (Projectile_data_t*)list_item_at(&projectileManager->active_pool, i);
        tile_t* projectile_tile = projectile->projectile_tile;
        Projectile_template_t projectile_template = projectile_templates[projectile->template];

        tile_move(projectile_tile, deltatime);

        if(tile_is_out_of_bounds(projectile_tile))
        {
            ReturnProjectile(projectile);
            continue;
        }

        if(projectile_template.target == PLAYER)
        {
            tile_t* player_tile = game_data->player->plane_tile;
            if(CheckCollisionRecs(tile_get_collision(projectile_tile), tile_get_collision(player_tile)))
            {
                PlayerDamage(projectile_template.damage);
                ReturnProjectile(projectile);
                // beacause i'm changing the list as i go
                i--;
            }
        }
        else
        {
            for(int e = 0; e < list_size(game_data->enemies); e++)
            {
                enemy_t* enemy = (enemy_t*)list_item_at(game_data->enemies, e);
                tile_t* enemy_tile = enemy->tile;

                if(CheckCollisionRecs(tile_get_collision(projectile_tile),tile_get_collision(enemy_tile)))
                {
                    DamageEnemy(enemy, projectile_template.damage);
                    ReturnProjectile(projectile);
                    // beacause i'm changing the list as i go
                    i--;
                    break;
                }
            }            
        }
    }
}

void ProjectileManagerDraw()
{
    for(int i = 0; i < list_size(&projectileManager->active_pool); i++)
    {
        Projectile_data_t* projectile = (Projectile_data_t*)list_item_at(&projectileManager->active_pool, i);
        tile_t* projectile_tile = projectile->projectile_tile;
        //tile_draw_collision(projectile_tile);
        tile_draw(projectile_tile);
    }
}

void ProjectileManagerUnload()
{
    for(int i = 0; i < list_size(&projectileManager->active_pool); i++)
    {
        Projectile_data_t* projectile = (Projectile_data_t*)list_item_at(&projectileManager->active_pool, i);
        tile_t* projectile_tile = projectile->projectile_tile;

        projectile->projectile_tile = NULL;

        free(projectile_tile);
        free(projectile);
    }

    list_destroy(&projectileManager->deactive_pool);

    for(int i = 0; i < list_size(&projectileManager->deactive_pool); i++)
    {
        Projectile_data_t* projectile = (Projectile_data_t*)list_item_at(&projectileManager->deactive_pool, i);
        tile_t* projectile_tile = projectile->projectile_tile;

        projectile->projectile_tile = NULL;

        free(projectile_tile);
        free(projectile);
    }

    list_destroy(&projectileManager->deactive_pool);

    free(projectileManager);

    projectileManager = NULL;
}

void AddNewProjectile(projectile_template template, Vector2 pos, Vector2 direction)
{
    Projectile_template_t projectile_template = projectile_templates[template];
    Projectile_data_t* projectile = NULL;
    tile_t* projectile_tile = NULL;

    if(list_size(&projectileManager->deactive_pool) > 0)
    {
        projectile = (Projectile_data_t*) list_pop(&projectileManager->deactive_pool);
        projectile_tile = projectile->projectile_tile;
    }
    else
    {
        projectile = (Projectile_data_t*)malloc(sizeof(Projectile_data_t));
        projectile_tile = (tile_t*)malloc(sizeof(tile_t));

        projectile->ID = projectileIdx;

        projectileIdx++;
    }

    tile_init(projectile_tile, game_data->atlas, GetRectangleFromVector2(pos, SPRITE_SIZE_32, SPRITE_SIZE_32));
    tile_change_texture(projectile_tile, sprite_rects[projectile_template.sprite], ROTATION_0);
    tile_change_movement(projectile_tile, direction, projectile_template.speed);
    tile_add_collision(projectile_tile, projectile_template.custom_collision);

    projectile->template = template;
    projectile->projectile_tile = projectile_tile;

    list_add(&projectileManager->active_pool, projectile);
}

void ReturnProjectile(Projectile_data_t* Projectile_ptr)
{
    list_remove_item(&projectileManager->active_pool, Projectile_ptr, Equal_projectiles);
    list_add(&projectileManager->deactive_pool, Projectile_ptr);
}

bool Equal_projectiles(void* p1, void* p2)
{
    Projectile_data_t* v1 = (Projectile_data_t*)p1;
    Projectile_data_t* v2 = (Projectile_data_t*)p2;

    return v1->ID == v2->ID;
}