#ifndef PLAYER_H
#define PLAYER_H

#include "utils\gamedata.h"

void PlayerInit(Game_t* game_data_ptr);

void PlayerUpdate(float deltatime);

void PlayerDraw();

void PlayerUnload();

static Game_t* game_data;

#endif //PLAYER_H