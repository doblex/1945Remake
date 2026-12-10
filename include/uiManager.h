#ifndef UI_MAN_H
#define UI_MAN_H

#include "utils\gamedata.h"

#define UI_BACKGROUND_RECT (Rectangle){0, SCREEN_PLAYABLE_HEIGHT, SCREEN_WIDTH, 100}

#define UI_BACKGROUND_COLOR (Color){87, 87, 87, 255}

#define UI_BAR_BACK_COLOR (Color) {117, 117, 117, 255}

void UIManagerInit(Game_t* game_data_ptr);
void UIManagerUpdate(float deltatime);
void UIManagerDraw();
void UIManagerUnload();

static Game_t* game_data;

#endif //UI_MAN_H