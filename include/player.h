#ifndef PLAYER_H
#define PLAYER_H

#include "utils\gamedata.h"

void PlayerInit(Game_t* game_data_ptr);

void PlayerUpdate(float deltatime);

void PlayerDraw();

void PlayerUnload();

void PlayerDamage(int damage);

static Game_t* game_data;

static float shootingTimer;

#endif //PLAYER_H