#include "enemyManager.h"


#include <math.h>
#include <stdlib.h>

#include "ProjectileManager.h"
#include "powerupManager.h"

#include "utils\const.h"

#include "utils\exitCodes.h"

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

    enemy_manager->noise_timer = 0;

    Sound exp_sound = LoadSound("resources/snd_explosion1.wav");

    if (!IsSoundValid(exp_sound))
    {
        TraceLog(LOG_ERROR, "Failed to load Explosion sound!");
        exit(EXIT_CODE_ERROR);
    }

    enemy_manager->enemy_kill = exp_sound;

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
    EnemyTrySpawn(deltatime);

    for(int i = 0; i < list_size(&enemy_manager->enemies); i++)
    {
        enemy_t* enemy = (enemy_t*)list_item_at(&enemy_manager->enemies, i);
        tile_t* enemy_tile = enemy->tile;
        enemy_template_t enemy_template = enemy_templates[enemy->template]; 

        if(enemy->template != BOSS1 && tile_is_out_of_bounds(enemy_tile))
        {
            RemoveEnemy(enemy);
            i--;
            continue;
        }

        enemy->shoot_cooldown -= deltatime;

        EnemyShoot(enemy);

        enemy->texture_index = (enemy->texture_index + 1) % enemy_template.texture_count;
        tile_change_texture(enemy_tile, sprite_rects[enemy_template.texture[enemy->texture_index]], ROTATION_0);

        if(enemy->template == BOSS1)
        {
            MoveBoss(enemy_tile, deltatime);
        }
        else
        {
            tile_move(enemy_tile, deltatime);
        }
    }
}

void MoveBoss(tile_t* enemy_tile, float deltatime)
{
    tile_move(enemy_tile, deltatime);

    Vector2 direction;

    enemy_manager->noise_timer -= deltatime;

    if (enemy_manager->noise_timer <= 0)
    {
        enemy_manager->noise_timer = 0.5f;
        direction = (Vector2){(float)GetRandomValue(-1, 1), (float)GetRandomValue(-1, 1)};
    }

    // Bordo destro
    if (enemy_tile->draw_position.x + enemy_tile->draw_position.width >= GetScreenWidth())
    {
        enemy_tile->draw_position.x = GetScreenWidth() - enemy_tile->draw_position.width;

        direction = (Vector2){-1, (float)GetRandomValue(-1, 1)};

        tile_change_movement(enemy_tile, direction, enemy_tile->movement_speed);
    }

    // Bordo sinistro
    if (enemy_tile->draw_position.x <= 0)
    {
        enemy_tile->draw_position.x = 0;

        direction = (Vector2){1, (float)GetRandomValue(-1, 1)};

        tile_change_movement(enemy_tile, direction, enemy_tile->movement_speed);
    }

    // Bordo superiore
    if (enemy_tile->draw_position.y <= 0)
    {
        direction = (Vector2){(float)GetRandomValue(-1, 1),1};

        tile_change_movement(enemy_tile, direction, enemy_tile->movement_speed);
    }

    // Bordo inferiore
    if (enemy_tile->draw_position.y + enemy_tile->draw_position.height >= GetScreenHeight())
    {
        direction = (Vector2){(float)GetRandomValue(-1, 1),-1};

        tile_change_movement(enemy_tile, direction, enemy_tile->movement_speed);
    }
}

void EnemyTrySpawn(float deltatime)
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

    if(enemy_manager->enemies_before_boss <= 0 && !enemy_manager->spawn_halted)
    {
        enemy_manager->spawn_halted = true;
        enemy_manager->enemies_before_boss = KILLS_BEFORE_BOSS;

        SpawnEnemy(BOSS1);
    }
}

void EnemyShoot(enemy_t* enemy)
{
    tile_t* enemy_tile = enemy->tile;
    enemy_template_t enemy_template = enemy_templates[enemy->template]; 

    if(enemy->shoot_cooldown <= 0)
    {
        enemy->shoot_cooldown = enemy_template.shoot_cooldown;

        if(enemy->template == BOSS1)
        {
            int qty = enemy_template.shoot_projectile_qty;
                
            float angle = (360 / qty) * DEG2RAD;

            for(int i = 1; i <= qty; i++)
            {
                Vector2 spawnPos = tile_current_center_pos(enemy_tile);

                Vector2 dir = {sinf(angle * i), cosf(angle * i)};

                AddNewProjectile(PROJECTILE_ENEMY_BASE, spawnPos, dir);
            }
        }
        else
        {
            Vector2 spawnPos;

            spawnPos.x = enemy_tile->draw_position.x;
            spawnPos.y = tile_current_center_pos(enemy_tile).y;

            // TODO complex enemy patterns
            AddNewProjectile(PROJECTILE_ENEMY_BASE, spawnPos, DIRECTION_DOWN);
        }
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

    UnloadSound(enemy_manager->enemy_kill);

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

    Rectangle dimensions = sprite_rects[enemy_template.texture[enemy->texture_index]];
    Vector2 rnd_pos = (Vector2) {GetRandomValue(10, SCREEN_WIDTH - dimensions.width - 10), 1};

    tile_init(enemy_tile, game_data->atlas, GetRectangleFromVector2(rnd_pos, dimensions.width, dimensions.height));
    tile_change_texture(enemy_tile, dimensions, ROTATION_0);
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

    if(enemy->current_health <= 0)
    {
        TrySpawnPowerUp(tile_current_center_pos(enemy->tile));
        RemoveEnemy(enemy);

        if(enemy->template == BOSS1)
        {
            enemy_manager->killed_boss++;
            enemy_manager->current_wave++;
            enemy_manager->spawn_halted = false;
            game_data->player->fuel = PLAYER_MAX_FUEL;
        }
        else
        {
            enemy_manager->killed_enemies++;
            enemy_manager->enemies_before_boss--;
        }

        PlaySound(enemy_manager->enemy_kill);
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

int GetTotalPoints()
{
    int total = 0;
    total += enemy_manager->killed_enemies * POINTS_ENEMY_BASE;
    total += enemy_manager->killed_boss * POINTS_ENEMY_BOSS;

    return total;
}

int GetTotalWaves()
{
    return enemy_manager->current_wave;
}