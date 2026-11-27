#pragma once


#include "Simulation.hpp"
#include "raylib.h"



class InputHandler {
public:
    void handleInput(Simulation& sim, Camera3D& camera);

private:
    void updateCamera(Camera3D& camera);
    // Initial camera angles in radians, tuned by hand so the camera looks at the origin
    float yaw_   = -2.35f;
    float pitch_ = -0.3f;

};