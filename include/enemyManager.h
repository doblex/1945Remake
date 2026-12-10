#ifndef ENEMY_MAN_H
#define ENEMY_MAN_H

#include <stdbool.h>

#include "utils\gamedata.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"

static const SpriteID plane1_textures[] = {
    SPRITE_ENEMY_PLANE1_0,
    SPRITE_ENEMY_PLANE1_1,
    SPRITE_ENEMY_PLANE1_2
};
static const SpriteID plane2_textures[] = {
    SPRITE_ENEMY_PLANE2_0,
    SPRITE_ENEMY_PLANE2_1,
    SPRITE_ENEMY_PLANE2_2
};
static const SpriteID plane3_textures[] = {
    SPRITE_ENEMY_PLANE3_0,
    SPRITE_ENEMY_PLANE3_1,
    SPRITE_ENEMY_PLANE3_2
};

static const SpriteID boss_textures[] = {
    SPRITE_ENEMY_BOSS1_0,
    SPRITE_ENEMY_BOSS1_1
};

typedef enum
{
    PLANE1,
    PLANE2,
    PLANE3,
    BOSS1,
    ENEMY_TEMPLATE_COUNT
} enemy_template;

typedef struct
{
    int health;
    float speed;
    const SpriteID* texture;
    int texture_count;
    float shoot_cooldown;
    int shoot_projectile_qty;
    float shoot_projectile_angle;
} enemy_template_t;

static const enemy_template_t enemy_templates[ENEMY_TEMPLATE_COUNT] = {
    {5, 80, plane1_textures, 3, 3, 4, 90},      //PLANE1
    {10, 80, plane2_textures, 3, 1, 2, 10},     //PLANE2
    {15, 80, plane3_textures, 3, 2, 6, 180},    //PLANE3
    {300, 80, boss_textures, 2 , 1 , 10, 360},   //BOSS1
};

typedef struct
{
    size_t ID;
    enemy_template template;
    tile_t* tile;
    int texture_index;
    int current_health;
    float shoot_cooldown;
} enemy_t;


typedef struct
{
    list_t enemies;
    list_t deactivated_enemies;

    bool spawn_halted;

    int killed_enemies;
    int killed_boss;

    int enemies_before_boss;

    int current_wave;

    float spawn_timer;

    Sound enemy_kill;

    //Boss
    float noise_timer;

} enemy_Manager_t;

void EnemyManagerInit(Game_t* game_data_ptr);
void EnemyManagerUpdate(float deltatime);

void EnemyTrySpawn(float deltatime);
void EnemyShoot(enemy_t* enemy);

void MoveBoss(tile_t* enemy_tile, float deltatime);

void EnemyManagerDraw();
void EnemyManagerUnload();
void SpawnEnemy(enemy_template template);
void DamageEnemy(enemy_t* enemy, int damage);
void RemoveEnemy(enemy_t* enemy);

bool Equal_enemies(void* p1, void* p2);

int GetTotalPoints();
int GetTotalWaves();

static Game_t* game_data;
static enemy_Manager_t* enemy_manager;

static size_t enemyIdx;

#endif // ENEMY_MAN_H