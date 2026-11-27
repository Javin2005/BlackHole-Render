# 02 — C++ refresher (with examples from our code)

## Headers and source files

A `.hpp` declares *what exists*; a `.cpp` defines *how it works*. Each `.cpp` is
compiled on its own, then the linker joins them.

```cpp
#pragma once            // include this header at most once per .cpp
#include "raylib.h"     // "..." = search our project first
#include <vector>       // <...> = system / library headers
```
The 2D code uses the older form of include guard: `#ifndef X / #define X / #endif`.
Same effect.

## Namespaces and constants

```cpp
namespace Physics {
    constexpr double G = 500.0;   // known at compile time, can't change
}
double f = Physics::G;            // :: reaches into a namespace or class
```

## Structs and classes

`struct` and `class` are the same thing except for the default access:
`struct` members are public, `class` members are private.

```cpp
class BlackHole {
public:
    BlackHole(Vector3 position, double mass = Physics::DEFAULT_MASS)  // default argument
        : position_(position), mass_(mass), active_(true)            // member initializer list
    { clampMass(); updateRadius(); }                                 // constructor body

    double getMass() const { return mass_; }   // const method: promises not to modify *this
private:
    double mass_;                              // trailing _ marks a member (our convention)
};
```

- **Initializer list** (`: a(x), b(y)`) builds members directly instead of
  building them empty and assigning later.
- **`explicit`** on a one-argument constructor (`explicit Simulation(Vector3 ...)`)
  stops the compiler from silently converting a `Vector3` into a `Simulation`.
- **Default member values**: `bool active = false;` inside the struct.

## References and const

```cpp
void drawFrame(const std::vector<Photon>& photons);  // no copy, read-only
void handleInput(Simulation& sim, Camera3D& camera);  // no copy, can modify
```
Passing a `std::vector<Photon>` *by value* would copy every photon (10 000 ×
~1.8 KB = 18 MB) every call. Pass big things by `const&`.

## static (three different meanings)

```cpp
static void drawFrame(...);          // in a class: no object needed → Renderer::drawFrame(...)
static int frameCounter = 0;         // in a function: keeps its value between calls
static std::vector<Vector3> stars;   // at file scope: only visible in this .cpp
```

## mutable

`mutable RayTracer rayTracer_;` may be changed even inside a `const` method.
It exists for caches and locks. Here it is a workaround for `draw()` being
`const`, and is a sign the design should change (see 01-architecture).

## Loops and auto

```cpp
for (auto& p : photons_) { ... }       // range-for; auto& = deduce type, take a reference
for (const auto& p : photons) { ... }  // read-only
auto k1v = accel(s.pos);               // auto deduces Vector3
```
Without `&`, `p` would be a copy and changes would be lost.

## Lambdas and templates

```cpp
template<typename AccelFn>                       // works for any callable type
static State rk4Step(State s, AccelFn accel, float dt) { auto a = accel(s.pos); ... }

rk4Step(s, [this](Vector3 pos) { return computeAcceleration(pos); }, dt);
//          ^^^^^^ capture list: what the lambda can see from outside
//                 [this] = our member functions; [&] = everything by reference; [=] = by copy
```

## Memory and containers

- `std::vector<T>`: growable array. `reserve(n)` allocates once up front,
  `push_back` appends, `pop_back` removes the last element, `clear` empties.
- **Swap-and-pop removal** (`Simulation::removeDeadPhotons`): overwrite the dead
  element with the last one and pop. O(1) per removal, but order changes.
- `std::remove_if` + `erase` (2D `main.cpp`): the "erase-remove idiom", keeps order.
- **RAII**: the constructor acquires a resource, the destructor releases it
  (`RayTracer` loads a texture / unloads it). Order of destruction matters: our
  `RayTracer` is destroyed after `CloseWindow()`, which is a bug.

## Casts

```cpp
(float)x                     // C-style cast (what the code uses now)
static_cast<float>(x)        // C++ style: explicit, searchable, safer
```

## raylib basics we use

| Call | Meaning |
|---|---|
| `InitWindow / CloseWindow` | Create / destroy the window and OpenGL context |
| `BeginDrawing / EndDrawing` | Start / present one frame |
| `BeginMode3D(camera) / EndMode3D` | Everything between is drawn in 3D world space |
| `Vector3Add, Vector3Scale, Vector3Normalize, ...` | `raymath.h` vector helpers |
| `rlBegin(RL_LINES) ... rlEnd()` | `rlgl.h`: low-level batched vertex drawing |
| `Image` vs `Texture2D` | Image = pixels in RAM (CPU); Texture = pixels in VRAM (GPU) |
