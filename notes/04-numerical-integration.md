# 04 — Numerical integration: from acceleration to motion

Physics gives us **acceleration** as a function of position: `a(x)`.
We need **position over time**. That means solving

```
dx/dt = v
dv/dt = a(x)
```

A computer can't do calculus, so we take small time steps `dt`.

## Euler (the simple way)

```
x_new = x + v · dt
v_new = v + a(x) · dt
```

It uses the slope at the *start* of the step for the whole step. Every step
adds a small error, and the errors pile up in one direction. An orbit that
should be a circle slowly spirals outward. Error per unit time ∝ `dt`.

The 2D version (`src/2d/physics.cpp`) uses a variant of Euler and makes up for
it with 8 sub-steps per frame.

## RK4 (Runge–Kutta, 4th order)

Sample the slope four times across the step and take a weighted average:

```
k1 = slope at the start                       (x,          v)
k2 = slope at the midpoint, using k1          (x + k1x·dt/2, v + k1v·dt/2)
k3 = slope at the midpoint, using k2          (x + k2x·dt/2, v + k2v·dt/2)
k4 = slope at the end, using k3               (x + k3x·dt,   v + k3v·dt)

x_new = x + dt/6 · (k1x + 2·k2x + 2·k3x + k4x)
v_new = v + dt/6 · (k1v + 2·k2v + 2·k3v + k4v)
```
where each `k?x` is a velocity and each `k?v` is an acceleration.

Error per unit time ∝ `dt⁴`: halve the step and the error drops 16×. That
is why 4 acceleration evaluations per step pay off.

**In the code:** `rk4Step` in `src/3d/Simulation.cpp` is a correct RK4 written
as a template, so it works with any acceleration function.
`RayTracer::tracePixel` has its own hand-written copy with two mistakes (see
`known-bugs.md`). Spotting those is a good exercise: compare it line by line
with the formulas above.

## Adaptive step size

Close to the hole things change fast; far away almost nothing happens. The
ray tracer scales its step with distance:

```cpp
float dt = fmaxf(0.05f, STEP_SIZE * sqrtf(dist / rs));
```
Big steps far away, small steps near the horizon. Fewer total steps for the
same accuracy.

## Sub-stepping

`Simulation::update` splits each frame's `dt` into 8 sub-steps. Smaller steps
make the motion more accurate, but the work goes up 8×. One improvement:
use a **fixed** physics `dt` (e.g. 1/240 s) instead of the frame time, so the
simulation behaves the same at 30 and 144 FPS.
