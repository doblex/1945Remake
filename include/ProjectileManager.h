#ifndef PROJ_MAN_H
#define PROJ_MAN_H

#include <stdbool.h>

#include "utils\enums.h"
#include "utils\gamedata.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"

#include "structs\list.h"

typedef enum
{
    PROJECTILE_PLAYER_BASE,
    PROJECTILE_ENEMY_BASE,
    PROJECTILE_TEMPLATE_COUNT
} projectile_template;

typedef struct
{
    //ProjectileType_t type;

    TargetType target;

    SpriteID sprite;

    Rectangle custom_collision;

    int damage;
    float speed;

} Projectile_template_t;

static const Projectile_template_t projectile_templates[PROJECTILE_TEMPLATE_COUNT] = {
    {ENEMY, SPRITE_PROJECTILE       , {0, 0, 0, 0}  , 2, 200},  //PROJECTILE_PLAYER_BASE
    {PLAYER, SPRITE_ENEMY_PROJECTILE, {14, 14, 6, 6}, 1, 200}   //PROJECTILE_ENEMY_BASE
};

//280 181 288 189  - 268 169

typedef struct
{
    list_t active_pool;
    list_t deactive_pool;
} Projectile_manager_t;



typedef struct
{
    size_t ID;

    tile_t* projectile_tile;

    projectile_template template;

} Projectile_data_t;

//TBD stat dei proiettili (tipo di movimento, durata, texture e comportamenti vari)

void ProjectileManagerInit(Game_t* game_data_ptr);

void ProjectileManagerUpdate(float deltatime);

void ProjectileManagerDraw();

void ProjectileManagerUnload();

/// @brief add a projectile to the manager
/// @param template the template of the projectile
/// @param pos position to spawn the projectile
/// @param direction direction to movew the projectile
void AddNewProjectile(projectile_template template, Vector2 pos, Vector2 direction);

void ReturnProjectile(Projectile_data_t* Projectile_ptr);

bool Equal_projectiles(void* p1, void* p2);

static Game_t* game_data;
static Projectile_manager_t* projectileManager;
static size_t projectileIdx;

#endif //PROJ_MAN_H