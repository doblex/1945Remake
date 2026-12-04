#ifndef TEXTURE_UTILS_H
#define TEXTURE_UTILS_H

#include "raylib\raylib.h"

#define SPRITE_SIZE_64 64
#define SPRITE_SIZE_32 32
#define SPRITE_SIZE_8 8

#define SPRITE_PIVOT_ORIGIN {0,0}
#define SPRITE_PIVOT_32_CENTRAL {SPRITE_SIZE_32/2, SPRITE_SIZE_32/2}

#define RECTANGLE_ZERO (Rectangle){0,0,0,0}

typedef enum
{
    SPRITE_PLAYER1,
    SPRITE_PLAYER2,
    SPRITE_PLAYER3,
    SPRITE_ENEMY_PLANE1,
    SPRITE_ENEMY_PLANE2,
    SPRITE_ENEMY_PLANE3,
    SPRITE_ENEMY_BOAT1,
    SPRITE_ENEMY_BOAT2,
    SPRITE_ENEMY_BOAT3,
    SPRITE_ENEMY_BOSS,
    SPRITE_BG_WATER1, 
    SPRITE_BG_WATER2, 
    SPRITE_BG_ISLE1,
    SPRITE_BG_ISLE2,
    SPRITE_BG_ISLE3,
    SPRITE_PROJECTILE,
    SPRITE_COUNT
} SpriteID;

static const Rectangle sprite_rects[SPRITE_COUNT] = {
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  0, 0, 0, 0 }, // Player
    {  269, 368, SPRITE_SIZE_32 - 2, SPRITE_SIZE_32 - 2}, // SPRITE_BG_WATER1
    {  302, 368, SPRITE_SIZE_32 - 2, SPRITE_SIZE_32 - 2}, // SPRITE_BG_WATER2
    {  103, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE1
    {  168, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE2
    {  233, 499, SPRITE_SIZE_64 , SPRITE_SIZE_64 }, // SPRITE_BG_ISLE3
    {  0, 0, 0, 0 } // Player
    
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

float GetRotationDegrees(Rotation rotation);

#endif //TEXTURE_UTILS_H