#ifndef BACKGROUND_H
#define BACKGROUND_H

#include "utils\gamedata.h"

void BackgroundInit(Game_t* game_data_ptr);

void BackgroundUpdate(float deltatime);

void BackgroundDraw();

void BackgroundUnload();

static Game_t* game_data;

#endif // BACKGROUND_H