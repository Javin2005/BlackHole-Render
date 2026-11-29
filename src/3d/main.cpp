#include "raylib.h"
#include "Simulation.hpp"
#include "InputHandler.hpp"
#include "Renderer.hpp"

int main()
{
    SetConfigFlags(FLAG_WINDOW_RESIZABLE | FLAG_MSAA_4X_HINT);
    InitWindow(1280, 720, "Black Hole 3D");
    SetTargetFPS(60);

    Renderer::initStars();

    {
        Camera3D camera = {InputHandler::START_POSITION, InputHandler::START_TARGET,
                           {0, 1, 0}, InputHandler::START_FOVY, CAMERA_PERSPECTIVE};
        Simulation sim({0, 0, 0});
        InputHandler input;
        input.syncFromCamera(camera);

        while (!WindowShouldClose())
        {
            input.handleInput(sim, camera);
            sim.update(camera);
            sim.draw(camera);
        }
    }
    CloseWindow();
    return 0;
}