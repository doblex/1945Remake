#include "uiManager.h"

#include "raylib\raymath.h"

#include "enemyManager.h"

void UIManagerInit(Game_t* game_data_ptr)
{
    game_data = game_data_ptr;
}

void UIManagerUpdate(float deltatime)
{

}

void UIManagerDraw()
{
    Rectangle bg_rect = UI_BACKGROUND_RECT;
    DrawRectangle(bg_rect.x, bg_rect.y, bg_rect.width, bg_rect.height, UI_BACKGROUND_COLOR);

    float life_icon_space = 200 / PLAYER_MAX_LIFE;

    Rectangle life_rect = (Rectangle) {bg_rect.x + 10, bg_rect.y + 10, life_icon_space, life_icon_space};

    for (int i = 0; i < PLAYER_MAX_LIFE; i++)
    {
        DrawTexturePro(game_data->atlas, sprite_rects[SPRITE_UI_LIFE], life_rect, Vector2Zero(), 0, i < game_data->player->life ? WHITE : BLACK);
        life_rect.x += life_icon_space;
    }

    Rectangle fuel_rect = (Rectangle) {bg_rect.x + 10, life_rect.y + life_icon_space + 10, 200, 20};
    Rectangle fuelbar_rect = (Rectangle) {fuel_rect.x + 3, fuel_rect.y + 3 , fuel_rect.width - 6,  fuel_rect.height - 6};

    float fuelbar_width = (fuelbar_rect.width / PLAYER_MAX_FUEL) * game_data->player->fuel;

    DrawRectangle(fuel_rect.x, fuel_rect.y, fuel_rect.width, fuel_rect.height, UI_BAR_BACK_COLOR);
    DrawRectangle(fuelbar_rect.x, fuelbar_rect.y, fuelbar_width, fuelbar_rect.height, ColorLerp(RED, GREEN, game_data->player->fuel / PLAYER_MAX_FUEL));

    DrawText("FUEL", fuel_rect.x + fuel_rect.width + 10, fuel_rect.y, fuel_rect.height, BLACK);

    Rectangle gameicon_sprite = sprite_rects[SPRITE_UI_GAMEICON];
    Rectangle gameicon_rect = (Rectangle) {bg_rect.width - 10 - gameicon_sprite.width, bg_rect.y + (bg_rect.height - gameicon_sprite.height) / 2, gameicon_sprite.width, gameicon_sprite.height};
    DrawTexturePro(game_data->atlas, gameicon_sprite, gameicon_rect, Vector2Zero(), 0, WHITE);

    Rectangle score_rect = (Rectangle) {fuel_rect.x + fuel_rect.width + 110, bg_rect.y + 10, bg_rect.width - 20, bg_rect.height - 20};

    DrawText(TextFormat("SCORE: %i", GetTotalPoints()) , score_rect.x + 10, score_rect.y, 20, BLACK);

    DrawText(TextFormat("WAVE NUMBER: %i", GetTotalWaves()) , score_rect.x + 10, score_rect.y + 30, 20, BLACK);
}

void UIManagerUnload()
{
    game_data = NULL;
}