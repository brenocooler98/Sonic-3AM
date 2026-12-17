#include "Game.hpp"
#include "raylib.h"

int main(int, char**) {
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_RESIZABLE);
#if defined(PLATFORM_ANDROID)
    InitWindow(0, 0, "Sonic 3AM");
#else
    InitWindow(1280, 720, "Sonic 3AM");
    SetWindowMinSize(640, 360);
    ChangeDirectory(TextFormat("%sassets", GetApplicationDirectory()));
#endif
    SetExitKey(KEY_NULL);
    SetTargetFPS(60);

    {
        Game game;
        game.load();
        while (!WindowShouldClose()) {
            game.frame(GetFrameTime());
        }
        game.unload();
    }
    CloseWindow();
    return 0;
}
