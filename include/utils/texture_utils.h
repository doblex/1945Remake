#ifndef TEXTURE_UTILS_H
#define TEXTURE_UTILS_H

#include "raylib\raylib.h"

#include "utils\const.h"

typedef enum
{
    SPRITE_NONE,
    SPRITE_PLAYER1,
    SPRITE_PLAYER2,
    SPRITE_PLAYER3,
    SPRITE_ENEMY_PLANE1_0,
    SPRITE_ENEMY_PLANE1_1,
    SPRITE_ENEMY_PLANE1_2,
    SPRITE_ENEMY_PLANE2_0,
    SPRITE_ENEMY_PLANE2_1,
    SPRITE_ENEMY_PLANE2_2,
    SPRITE_ENEMY_PLANE3_0,
    SPRITE_ENEMY_PLANE3_1,
    SPRITE_ENEMY_PLANE3_2,
    SPRITE_ENEMY_BOSS1_0,
    SPRITE_ENEMY_BOSS1_1,
    SPRITE_BG_WATER1, 
    SPRITE_BG_WATER2, 
    SPRITE_BG_ISLE1,
    SPRITE_BG_ISLE2,
    SPRITE_BG_ISLE3,
    SPRITE_PROJECTILE,
    SPRITE_ENEMY_PROJECTILE,
    SPRITE_UI_LIFE,
    SPRITE_UI_GAMEICON,
    SPRITE_COUNT
} SpriteID;

static const Rectangle sprite_rects[SPRITE_COUNT] = {
    {  0, 0, 0, 0}, // SPRITE_NONE
    {  301, 103, SPRITE_SIZE_64, SPRITE_SIZE_64}, // SPRITE_PLAYER1
    {  301, 169, SPRITE_SIZE_64, SPRITE_SIZE_64}, // SPRITE_PLAYER2
    {  301, 235, SPRITE_SIZE_64, SPRITE_SIZE_64}, // SPRITE_PLAYER3
    {  202, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE1_0
    {  235, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE1_1
    {  268, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE1_2
    {  4, 499, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE2_0
    {  37, 499, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE2_1
    {  70, 499, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE2_2
    {  103, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE3_0
    {  136, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE3_1
    {  169, 466, SPRITE_SIZE_32, SPRITE_SIZE_32 }, // SPRITE_ENEMY_PLANE3_2
    {  466, 301, SPRITE_SIZE_32, SPRITE_SIZE_192 }, // SPRITE_ENEMY_BOSS1_0
    {  508, 301, SPRITE_SIZE_32, SPRITE_SIZE_192 }, // SPRITE_ENEMY_BOSS1_1
    {  268, 367, SPRITE_SIZE_32, SPRITE_SIZE_32}, // SPRITE_BG_WATER1
    {  301, 367, SPRITE_SIZE_32, SPRITE_SIZE_32}, // SPRITE_BG_WATER2
    {  103, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE1
    {  168, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE2
    {  233, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE3
    {  70, 202, SPRITE_SIZE_32, SPRITE_SIZE_32}, // SPRITE_PROJECTILE
    {  268, 169, SPRITE_SIZE_32, SPRITE_SIZE_32}, // SPRITE_ENEMY_PROJECTILE
    {  202, 268, SPRITE_SIZE_32, SPRITE_SIZE_32}, // SPRITE_UI_LIFE
    {  704, 405, 112, 55} // SPRITE_UI_GAMEICON
};

typedef enum Rotation
{
    ROTATION_0 = 0,
    ROTATION_45,
    ROTATION_90,
    ROTATION_135,
    ROTATION_180,
    ROTATION_225,
    ROTATION_270,
    ROTATION_315
} Rotation;

/// @brief Get a float number from an Rotation enum
/// @param rotation Rotation enmu to transform
/// @return the value in float rotation
float GetRotationDegrees(Rotation rotation);

/// @brief Get rectangle from a vector 2, passing width and height
/// @param pos the pos of the upper-left point
/// @param width the width of the Rectangle
/// @param height the height of the Rectangle
/// @return return a Rectangle with the selected dimensions
Rectangle GetRectangleFromVector2(Vector2 pos, float width, float height);

#endif //TEXTURE_UTILS_H