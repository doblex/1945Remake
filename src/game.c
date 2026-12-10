#include "game.h"

#include <time.h>

#include "background.h"
#include "player.h"
#include "ProjectileManager.h"
#include "enemyManager.h"
#include "uiManager.h"
#include "powerupManager.h"

#include "raylib\raylib.h"

#include "stdlib.h"

#include "utils\exitCodes.h"

void InitGameAssets(Game_t* game_data)
{
    Texture2D atlas = LoadTexture("resources/1945_atlas.png");

    if(atlas.id == 0)
    {
        TraceLog(LOG_ERROR, "Failed to load texture: resources/1945_atlas.png");
        CloseWindow();
        exit(EXIT_CODE_ERROR);
    }

    game_data->atlas = atlas;
}

void InitGameSounds(Game_t* game_data)
{
    InitAudioDevice();
    Music bg_music = LoadMusicStream("resources/background.mp3");

    if(!IsMusicValid(bg_music))
    {
        TraceLog(LOG_ERROR, "Failed to load MUSIC: resources/background.mp3");
        CloseWindow();
        exit(EXIT_CODE_ERROR);
    }

    SetMusicVolume(bg_music, .5f);
    PlayMusicStream(bg_music);
    game_data->bg_music = bg_music;
}

void GameUnload()
{
    game_data->player = NULL;
    UnloadTexture(game_data->atlas);
    StopMusicStream(game_data->bg_music);
    UnloadMusicStream(game_data->bg_music);

    CloseAudioDevice();

    free(game_data);
}

int GameLoop()
{
    game_data = (Game_t*)malloc(sizeof(Game_t));

    game_data->game_ended = false;

    SetRandomSeed(time(NULL));

    CHECK_INIT(InitGameAssets(game_data));
    CHECK_INIT(InitGameSounds(game_data));

    //init 
    CHECK_INIT(BackgroundInit(game_data));
    CHECK_INIT(PlayerInit(game_data));
    CHECK_INIT(EnemyManagerInit(game_data));
    CHECK_INIT(ProjectileManagerInit(game_data));
    CHECK_INIT(UIManagerInit(game_data));
    CHECK_INIT(PowerupManagerInit(game_data));
    
    

    // Main game loop
    while (!WindowShouldClose() && !(game_data->game_ended))
    {
        ClearBackground(BLACK);

        float deltatime = GetFrameTime();

        // Update
        //----------------------------------------------------------------------------------
        BackgroundUpdate(deltatime);
        PlayerUpdate(deltatime);
        EnemyManagerUpdate(deltatime);
        ProjectileManagerUpdate(deltatime);
        UIManagerUpdate(deltatime);
        PowerupManagerUpdate(deltatime);
        UpdateMusicStream(game_data->bg_music);


        //----------------------------------------------------------------------------------

        // Draw
        //----------------------------------------------------------------------------------
        BeginDrawing();
            BackgroundDraw();
            PlayerDraw();
            EnemyManagerDraw();
            ProjectileManagerDraw();
            UIManagerDraw();
            PowerupManagerDraw();
        EndDrawing();
        //----------------------------------------------------------------------------------
    }

    //Unload
    BackgroundUnload();
    PlayerUnload();
    EnemyManagerUnload();
    ProjectileManagerUnload();
    UIManagerUnload();
    PowerupManagerUnload();



    GameUnload();

    return EXIT_CODE_SUCCESS;
}