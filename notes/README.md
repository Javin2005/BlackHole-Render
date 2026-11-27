# Notes

Study notes for BlackHole-Render. Each file explains one part of the project:
first the idea and the math, then where it lives in the code.

| File | Topic |
|---|---|
| [01-architecture.md](01-architecture.md) | How the program is put together and what happens in one frame |
| [02-cpp-refresher.md](02-cpp-refresher.md) | The C++ syntax used in this project, with examples from our code |
| [03-gravity-and-light.md](03-gravity-and-light.md) | Schwarzschild radius, photon sphere, ISCO, and how light bends |
| [04-numerical-integration.md](04-numerical-integration.md) | Euler vs. RK4: turning "acceleration" into motion |
| [05-ray-tracing.md](05-ray-tracing.md) | Shooting rays from the camera, lensing, hitting the disk |
| [06-color-doppler-redshift.md](06-color-doppler-redshift.md) | Doppler shift, gravitational redshift, beaming, temperature colors |
| [07-performance-and-threads.md](07-performance-and-threads.md) | The 16.6 ms frame budget, data layout, and multithreading |
| [known-bugs.md](known-bugs.md) | Bugs found during the review, to fix in the bug-fix phase |

The roadmap and goal tree are in [`../docs/goals.md`](../docs/goals.md).

**Units.** The simulation uses made-up units: `G = 500`, `c = 1000` (see
`include/3d/Constants.hpp`). With the default mass `M = 10000` the
Schwarzschild radius is `rs = 2GM/c² = 10` world units. All formulas in these
notes work in any units as long as you are consistent.
