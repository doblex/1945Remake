#include "enemyManager.h"

#include <stdlib.h>

#include "ProjectileManager.h"

#include "utils\const.h"

void EnemyManagerInit(Game_t* game_data_ptr)
{
    game_data = game_data_ptr;

    enemy_manager = (enemy_Manager_t*)malloc(sizeof(enemy_Manager_t));

    list_init(&enemy_manager->enemies);
    list_init(&enemy_manager->deactivated_enemies);

    game_data->enemies = &enemy_manager->enemies;

    enemy_manager->spawn_halted = false;
    enemy_manager->killed_enemies = 0;
    enemy_manager->killed_boss = 0;
    enemy_manager->enemies_before_boss = KILLS_BEFORE_BOSS;
    enemy_manager->current_wave = 1;
    enemy_manager->spawn_timer = 5;

    for(int i = 0; i < ENEMY_STARTING_POOL; i++)
    {
        enemy_t* enemy = (enemy_t*)malloc(sizeof(enemy_t));
        tile_t* enemy_tile = (tile_t*)malloc(sizeof(tile_t));

        enemy->ID = enemyIdx;

        enemyIdx++;

        tile_init(enemy_tile,game_data->atlas, POS_OUT_OF_BOUNDS);

        enemy->tile = enemy_tile;

        list_add(&enemy_manager->deactivated_enemies, enemy);
    }
}
void EnemyManagerUpdate(float deltatime)
{
    if(!enemy_manager->spawn_halted)
    {
        enemy_manager->spawn_timer -= deltatime;

        if(enemy_manager->spawn_timer <= 0)
        {
            SpawnEnemy(GetRandomValue(PLANE1, PLANE3));
            enemy_manager->spawn_timer = GetRandomValue(ENEMY_SPAWN_COOLDOWN_DOWN, ENEMY_SPAWN_COOLDOWN_UP);
        }
    }

    if(enemy_manager->enemies_before_boss <= 0)
    {
        enemy_manager->spawn_halted = true;
        enemy_manager->enemies_before_boss = KILLS_BEFORE_BOSS;

        // spawn boss
    }

   for(int i = 0; i < list_size(&enemy_manager->enemies); i++)
    {
        enemy_t* enemy = (enemy_t*)list_item_at(&enemy_manager->enemies, i);
        tile_t* enemy_tile = enemy->tile;
        enemy_template_t enemy_template = enemy_templates[enemy->template]; 

        if(tile_is_out_of_bounds(enemy_tile))
        {
            RemoveEnemy(enemy);
            i--;
            continue;
        }

        enemy->shoot_cooldown -= deltatime;

        if(enemy->shoot_cooldown <= 0)
        {
            
            enemy->shoot_cooldown = enemy_template.shoot_cooldown;

            Vector2 spawnPos;

            spawnPos.x = enemy_tile->draw_position.x;
            spawnPos.y = tile_current_center_pos(enemy_tile).y;

            // TODO complex enemy patterns
            AddNewProjectile(PROJECTILE_ENEMY_BASE, spawnPos, DIRECTION_DOWN);
        }

        // TODO changing texture every frame
        enemy->texture_index = (enemy->texture_index + 1) % enemy_template.texture_count;
        tile_change_texture(enemy_tile, sprite_rects[enemy_template.texture[enemy->texture_index]], ROTATION_0);
        tile_move(enemy_tile, deltatime);
    }
}
void EnemyManagerDraw()
{
    for(int i = 0; i < list_size(&enemy_manager->enemies); i++)
    {
        enemy_t* enemy = (enemy_t*)list_item_at(&enemy_manager->enemies, i);
        tile_t* enemy_tile = enemy->tile;
        tile_draw(enemy_tile);
    }
}
void EnemyManagerUnload()
{
    for(int i = 0; i < list_size(&enemy_manager->enemies); i++)
    {
        enemy_t* enemy = (enemy_t*)list_item_at(&enemy_manager->enemies, i);
        tile_t* enemy_tile = enemy->tile;

        enemy->tile = NULL;

        free(enemy_tile);
        free(enemy);
    }

    list_destroy(&enemy_manager->enemies);

    for(int i = 0; i < list_size(&enemy_manager->deactivated_enemies); i++)
    {
        enemy_t* enemy = (enemy_t*)list_item_at(&enemy_manager->deactivated_enemies, i);
        tile_t* enemy_tile = enemy->tile;

        enemy->tile = NULL;

        free(enemy_tile);
        free(enemy);
    }

    list_destroy(&enemy_manager->deactivated_enemies);

    free(enemy_manager);

    enemy_manager = NULL;
    game_data = NULL;
}

void SpawnEnemy(enemy_template template)
{
    enemy_template_t enemy_template = enemy_templates[template];
    enemy_t* enemy = NULL;
    tile_t* enemy_tile = NULL;

    if(list_size(&enemy_manager->deactivated_enemies) > 0)
    {
        enemy = (enemy_t*) list_pop(&enemy_manager->deactivated_enemies);
        enemy_tile = enemy->tile;
    }
    else
    {
        enemy = (enemy_t*)malloc(sizeof(enemy_t));
        enemy_tile = (tile_t*)malloc(sizeof(tile_t));

        enemy->ID = enemyIdx;

        enemyIdx++;
    }

    enemy->texture_index = 0;

    Vector2 rnd_pos = (Vector2) {GetRandomValue(10, SCREEN_WIDTH - SPRITE_SIZE_32 - 10), 1};

    tile_init(enemy_tile, game_data->atlas, GetRectangleFromVector2(rnd_pos, SPRITE_SIZE_32, SPRITE_SIZE_32));
    tile_change_texture(enemy_tile, sprite_rects[enemy_template.texture[enemy->texture_index]], ROTATION_0);
    tile_change_movement(enemy_tile, DIRECTION_DOWN, enemy_template.speed);

    enemy->template = template;
    enemy->tile = enemy_tile;
    enemy->current_health = enemy_template.health;
    enemy->shoot_cooldown = enemy_template.shoot_cooldown;

    list_add(&enemy_manager->enemies, enemy);
}

void DamageEnemy(enemy_t* enemy, int damage)
{
    enemy->current_health -= damage;

    if(enemy->current_health)
    {
        // TODO add explosion
        RemoveEnemy(enemy);
        enemy_manager->killed_enemies++;
        enemy_manager->enemies_before_boss--;
    }
}

void RemoveEnemy(enemy_t* enemy)
{
    list_remove_item(&enemy_manager->enemies, enemy, Equal_enemies);
    list_add(&enemy_manager->deactivated_enemies, enemy);
}

bool Equal_enemies(void* p1, void* p2)
{
    enemy_t* v1 = (enemy_t*)p1;
    enemy_t* v2 = (enemy_t*)p2;

    return v1->ID == v2->ID;
}

// TODO funzioni di spawn nemici base + spawn boss e blocco ondata
// manca il calcolo dello sparo migliorato
// UI
