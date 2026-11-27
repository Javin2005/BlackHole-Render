# 07 — Performance and multithreading

## The budget

60 FPS = **16.6 ms per frame** for input + physics + drawing. Measure before
optimizing: raylib's `GetTime()` around each phase is enough to start.

## Where the time goes today (10 000 photons)

| Work | Count per frame | Notes |
|---|---|---|
| Physics | 10 000 × 8 sub-steps × 4 RK4 evaluations = 320 000 accelerations | Cheap. A few ms on one core |
| Trail history writes | 80 000 writes, 8 per photon | The trail only covers ~19 frames |
| **Trail drawing** | 10 000 × 149 segments ≈ **3 million vertices** | Immediate-mode rlgl. **The real bottleneck** |
| `removeDeadPhotons` | copies 1.8 KB per removal | Photon holds its history inline |

So multithreading the physics alone will *not* reach 60 FPS. The trails need
fixing first: fewer points (save once per frame), shorter trails, or move them
to a GPU buffer and draw with one call.

## Data layout

`Photon` is ~1.8 KB because of the history array. The physics loop only needs
position and velocity (24 bytes) but drags the whole struct through the CPU
cache. Two common fixes:

- **Split hot and cold data:** keep `pos/vel` in one array, trails in another.
- **Structure of Arrays (SoA):** `std::vector<Vector3> positions, velocities;`
  instead of a vector of structs. Better for the cache and for SIMD.

## Multithreading basics

Each photon's update only reads its own state and the (unchanging) black hole.
That makes the problem **embarrassingly parallel**: split the array into
chunks, one per core.

```cpp
#include <thread>
unsigned n = std::thread::hardware_concurrency();
std::vector<std::thread> workers;
for (unsigned t = 0; t < n; ++t) {
    size_t begin = photons.size() * t / n;
    size_t end   = photons.size() * (t + 1) / n;
    workers.emplace_back([&, begin, end] {
        for (size_t i = begin; i < end; ++i) updatePhoton(photons[i], dt);
    });
}
for (auto& w : workers) w.join();   // wait for all of them
```

Rules to keep it correct:

- **No two threads write the same memory** (a *data race*: undefined behavior).
  Here each thread writes only its own range. ✓
- **Don't add/remove photons while threads run.** Spawn and remove on the main thread.
- **Don't call raylib drawing functions from worker threads.** OpenGL lives on the main thread.
- Creating threads every frame costs ~tens of µs each. Fine to start with; a
  **thread pool** (threads created once, fed work every frame) is the next step.

The CPU ray tracer splits the same way: rows of pixels per thread.

## CPU vs GPU

A CPU has ~8–16 cores. A GPU has thousands of small ones. Per-pixel ray
marching is the ideal GPU job, which is why the realistic plasma renderer is
planned as a GLSL fragment shader. The CPU threading work is still valuable
for the particle simulation and for learning.
