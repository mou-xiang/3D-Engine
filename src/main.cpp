#include "raylib.h"
#include "camera.h"
#include "model_manager.h"
#include <iostream>

int main() {
    SetConfigFlags(FLAG_MSAA_4X_HINT | FLAG_WINDOW_RESIZABLE);
    InitWindow(1280, 720, "3D Game");
    SetTargetFPS(0);  // 0 = unlimited FPS
    DisableCursor();

    CameraController camera;
    camera.Init({ 8, 6, 8 }, { 0, 0, 0 });

    ModelManager models;
    try {
        models.LoadFromJson("assets/models.json");
    } catch (const std::exception& e) {
        std::cerr << "Failed to load models: " << e.what() << "\n";
        return 1;
    }

    while (!WindowShouldClose()) {
        camera.Update();

        BeginDrawing();
        ClearBackground({ 30, 30, 35, 255 });

        BeginMode3D(camera.GetCamera());
        DrawGrid(20, 1.0f);
        models.DrawAll();
        EndMode3D();

        DrawFPS(10, 10);
        DrawText("Mouse: look | WASD: move | SPACE: up | SHIFT: down | Wheel: zoom",
                 10, 36, 16, LIGHTGRAY);
        DrawText("Edit assets/models.json to add models",
                 10, 56, 16, LIGHTGRAY);

        EndDrawing();
    }

    models.UnloadAll();
    CloseWindow();
    return 0;
}
