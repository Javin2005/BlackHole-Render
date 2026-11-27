# 01 — Architecture

## The pieces

```
main.cpp
 ├── Camera3D camera          (raylib struct: position, target, up, fovy)
 ├── InputHandler input       reads keyboard/mouse, moves the camera, pokes the Simulation
 └── Simulation sim           owns the world
      ├── BlackHole blackHole_        position + mass → rs, photon sphere, ISCO
      ├── std::vector<Photon> photons_ every light particle and disk particle
      └── RayTracer rayTracer_        CPU ray tracer (toggled with T)

Renderer (static functions, no state except the star list)
      draws everything Simulation hands it
```

| File | Responsibility |
|---|---|
| `Constants.hpp` | `namespace Physics`: G, c, mass limits, photon limit |
| `BlackHole.hpp` | Mass and position. Derived radii: `rs = 2GM/c²`, photon sphere `1.5 rs`, ISCO `3 rs` |
| `Photon.hpp` | Position, velocity, a ring buffer of the last 150 positions (the trail), color |
| `Simulation.*` | Physics step for every photon (RK4), spawning, removing dead photons |
| `RayTracer.*` | One ray per pixel at 320×180, writes an `Image`, uploads it to a `Texture2D` |
| `Renderer.*` | Draws spheres, trails, photon bodies, stars, HUD |
| `InputHandler.*` | Fly camera (yaw/pitch), key bindings |

## One frame

```
while (!WindowShouldClose()):
    input.handleInput(sim, camera)
        updateCamera: L + mouse changes yaw/pitch, WASD/QE moves, wheel changes FOV
        keys: click = spawn photon, G = disk, arrows = mass, T = ray tracing, ...
    sim.update(camera)
        dt = GetFrameTime(); split into 8 sub-steps
        for every active photon: 8 × updatePhoton → RK4 step, save trail point
        every 10th frame: remove dead photons
    sim.draw(camera)
        if ray tracing: every 2nd frame → rayTracer_.render() + uploadTexture()
        Renderer::drawFrame(...)
            BeginDrawing → BeginMode3D → spheres, trails, bodies → EndMode3D
            → stars → HUD → EndDrawing
```

## Things to notice (and that we will change)

- **Simulation knows about rendering.** `Simulation::draw` calls the ray tracer
  and the renderer, and has to use `mutable` to do it from a `const` method.
  Better: `main` (or an `App` class) owns a `Renderer` object, and the
  simulation only does physics.
- **Two copies of the gravity code** (`Simulation::computeAcceleration` and
  `RayTracer::computeAcceleration`). One already drifted: the ray tracer's
  RK4 is wrong. Better: one `physics/Gravity.hpp` used by both.
- **`Photon` is used for two different things**: light rays and disk gas. Light
  moves at c and follows null geodesics; gas is matter and orbits. They should be
  two types (`LightRay`, `PlasmaParticle`).
- **Renderer is all `static`** with a file-level `static std::vector` for stars.
  That is a global in disguise. A normal class with members is easier to extend
  (settings, shaders, star catalog).
