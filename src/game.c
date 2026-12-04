#include "game.h"
#include "background.h"
#include "player.h"

#include "raylib\raylib.h"

#include "stdlib.h"

#include "utils\exitCodes.h"

static Texture2D atlasTexture;

void InitGameLoopAssets()
{
    atlasTexture = LoadTexture("resources/1945_atlas.png");

    if(atlasTexture.id == 0)
    {
        TraceLog(LOG_ERROR, "Failed to load texture: resources/1945_atlas.png");
        CloseWindow();
        exit(EXIT_CODE_ERROR);
    }
}

void InitGameLoopSounds()
{

}

void InitGameLoop()
{
    InitGameLoopAssets();
    InitGameLoopSounds();
}

int GameLoop()
{
    InitGameLoop();

    //init
    BackgroundInit(atlasTexture);
    PlayerInit(atlasTexture);
    

    // Main game loop
    while (!WindowShouldClose())
    {
        ClearBackground(BLACK);

        float deltatime = GetFrameTime();

        // Update
        //----------------------------------------------------------------------------------
        BackgroundUpdate(deltatime);
        PlayerUpdate(deltatime);

        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            BackgroundDraw();
            PlayerDraw();
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    //Unload
    BackgroundUnload();
    PlayerUnload();

    return EXIT_CODE_SUCCESS;
}