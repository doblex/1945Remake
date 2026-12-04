#include "raylib/raylib.h"
#include "utils/exitCodes.h"
#include "utils/enums.h"
#include "utils/const.h"
#include "mainmenu.h"
#include "game.h"


bool InitGame(ExitCode exitCode)
{
    exitCode = EXIT_CODE_SUCCESS;
    const int screenWidth = SCREEN_WIDTH;
    const int screenHeight = SCREEN_HEIGHT;

    const char* appDir = GetApplicationDirectory();
    TraceLog(LOG_INFO, "App directory: %s", appDir);

    ChangeDirectory(appDir);

    InitWindow(screenWidth, screenHeight, "raylib [core] example - basic window");

    SetTargetFPS(60);               // Set our game to run at 60 frames-per-second

    return true; // Return true to indicate successful initialization
}

bool MainLoop(ExitCode exitCode)
{
    ShowSplashScreen();

        NextGameScreen nextScreen = ShowMainMenu();

    while (nextScreen != EXIT)
    {
        switch (nextScreen)
        {
            case GAMEPLAY:
                TraceLog(LOG_INFO, "Next screen: GAMEPLAY");
                GameLoop();
                break;
            case EXIT:
                TraceLog(LOG_INFO, "Next screen: EXIT");
                CloseWindow();
                return EXIT_CODE_SUCCESS;
                break;
            default:
                TraceLog(LOG_INFO, "Default case reached in MainLoop, exiting.");
                CloseWindow();
                return EXIT_CODE_ERROR;
                break;
        }

        nextScreen = ShowMainMenu();
    }

    return EXIT_CODE_SUCCESS;
}


//------------------------------------------------------------------------------------
// Program main entry point
//------------------------------------------------------------------------------------
int main(void)
{
    ExitCode exitCode = EXIT_CODE_SUCCESS;

    // Initialization
    //--------------------------------------------------------------------------------------
    if (!InitGame(exitCode))
    {
        TraceLog(LOG_ERROR, "Failed to initialize the game.");
        return EXIT_CODE_INIT_FAILED;
    }
    //--------------------------------------------------------------------------------------

     if(!MainLoop(exitCode))
    {
        TraceLog(LOG_ERROR, "Failed to run the main loop.");
        return EXIT_CODE_MAIN_LOOP_FAILED;
    }

    return exitCode;
}