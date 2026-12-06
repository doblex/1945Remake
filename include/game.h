#ifndef GAME_H
#define GAME_H

#include <stdio.h>

#include "utils\gamedata.h"

#define CHECK_INIT(FUNCTION)        \
    do {                            \
        puts("INIT: " #FUNCTION); \
        FUNCTION;                   \
        puts("END INIT: " #FUNCTION);  \
    } while (0)

static Game_t* game_data;

void InitGameAssets(Game_t* game_data);
void InitGameSounds(Game_t* game_data);

void GameUnload();

int GameLoop();

#endif // GAME_H