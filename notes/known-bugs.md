# Known bugs (found in the code review)

To fix in the bug-fix phase. Line numbers are as of the English-translation commit.

| # | Where | Bug | Hint |
|---|---|---|---|
| 1 | `src/3d/RayTracer.cpp:165` | RK4: `vel4` uses `dt * 0.5f` | The 4th sample is at the *end* of the step |
| 2 | `src/3d/RayTracer.cpp:169` | RK4: `k4p = vel3` | Should be the velocity of the 4th sample |
| 3 | `src/3d/RayTracer.cpp:137` | Disk crossing divides by `PHOTON_SPEED` | Interpolate between previous and current position (note 05) |
| 4 | `src/3d/Renderer.cpp:142` | Ray-traced texture drawn inside `BeginMode3D` | It's a 2D overlay: draw it before `BeginMode3D` |
| 5 | `include/3d/Constants.hpp:19` | `MAX_PHOTONS` is a `double`, printed with `%i` | Undefined behavior → garbage in the HUD. Make it `int` |
| 6 | `src/3d/Renderer.cpp:41` | Stars behind the camera get projected onto the screen | Skip stars with `dot(toStar, forward) < 0` |
| 7 | `src/3d/Renderer.cpp` | Stars are drawn after the 3D scene, on top of everything | Draw the background first |
| 8 | `src/3d/InputHandler.cpp:30` | Movement is per frame, not per second | Multiply by `GetFrameTime()` |
| 9 | `src/3d/main.cpp` | `Simulation` (and its texture) is destroyed after `CloseWindow()` | Put the objects in a scope that ends before `CloseWindow()` |
| 10 | `src/3d/Simulation.cpp:84` | `static int frameCounter` is shared by every `Simulation` | Make it a member |
| 11 | `src/3d/Simulation.cpp:142` | `#include` in the middle of the file | Move it to the top (or remove when Simulation stops drawing) |
| 12 | `src/3d/RayTracer.cpp` | Aspect ratio fixed at 16:9 regardless of window size | Use the window's aspect, or size the image from it |
| 13 | `include/3d/InputHandler.hpp` | Initial yaw/pitch guessed by hand, duplicated in reset | Compute them from the camera direction with `atan2` / `asin` |
| 14 | physics | Light uses Newton + correction + speed clamp | Use the exact `h²` formula (note 03) |
