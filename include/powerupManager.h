#ifndef POWERUP_MAN_H
#define POWERUP_MAN_H

#include "utils\gamedata.h"
#include "utils\tiles.h"
#include "utils\texture_utils.h"

typedef enum
{
    POWERUP_HEALTH,
    POWERUP_COUNT
} powerup_type;

static const SpriteID powerup_sprites[POWERUP_COUNT] = {
        SPRITE_UI_LIFE //POWERUP_HEALTH
};

typedef struct
{
    size_t ID;
    powerup_type type;
    tile_t* tile;
} powerup_t;

void PowerupManagerInit(Game_t* game_data_ptr);

void PowerupManagerUpdate(float deltatime);

void PowerupManagerDraw();

void PowerupManagerUnload();

/// @brief try to spawn a powerup
/// @param pos the position to spawn the powerup
void TrySpawnPowerUp(Vector2 pos);
void RemovePowerUp(powerup_t* powerup);

bool Equal_powerup(void* p1, void* p2);

static Game_t* game_data;
static size_t powerupIdx;

static list_t powerups;
static list_t powerups_deactive;

#endif // POWERUP_MAN_H