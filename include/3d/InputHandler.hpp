#pragma once


#include "Simulation.hpp"
#include "raylib.h"



class InputHandler {
public:
    static constexpr Vector3 START_POSITION = {150.0f, 100.0f, 150.0f};
    static constexpr Vector3 START_TARGET   = {0.0f, 0.0f, 0.0f};
    static constexpr float   START_FOVY     = 45.0f;

    void handleInput(Simulation& sim, Camera3D& camera);
    void syncFromCamera(const Camera3D& camera);

private:
    void updateCamera(Camera3D& camera);
    float yaw_   = 0.0f;
    float pitch_ = 0.0f;

};