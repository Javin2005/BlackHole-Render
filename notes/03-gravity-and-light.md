# 03 — Gravity and light around a black hole

We model a **Schwarzschild black hole**: not spinning, no charge. It is fully
described by one number, its mass `M`.

## The important radii

| Name | Radius | Meaning |
|---|---|---|
| Event horizon (Schwarzschild radius) | `rs = 2GM / c²` | Nothing, not even light, comes back from inside |
| Photon sphere | `1.5 rs` | Light can orbit in a (unstable) circle here |
| ISCO | `3 rs` | Innermost Stable Circular Orbit for matter. Inside it gas spirals in. This is the inner edge of the accretion disk |

Where they come from in code: `include/3d/BlackHole.hpp` (`getRadius`,
`getPhotonSphere`, `getISCO`).

**Why `rs = 2GM/c²`?** A quick (not rigorous, but it gives the right answer)
argument: escape velocity is `v = √(2GM/r)`. Set `v = c` and solve for `r`.

## How light bends: the real equation

In Schwarzschild spacetime the path of light in its orbital plane obeys
(with `u = 1/r` and `φ` the angle around the hole):

```
d²u/dφ² + u = (3/2) · rs · u²
```

Without the right-hand side, the solution is `u = sin(φ)/b`, which is a
straight line (`b` is the impact parameter, the closest-approach distance of the
undeflected line). The right-hand side is pure general relativity. It is what
bends light and lets it circle the hole at `r = 1.5 rs`. You can check that: a
circle has `u'' = 0`, so `u = 1.5 rs u²`, so `r = 1/u = 1.5 rs`.

### Turning that into something we can simulate

We want to move a point in ordinary 3D x/y/z space with an acceleration, like
the rest of the code does. There is a neat trick: a particle in *flat space*
with this acceleration

```
a = -(3/2) · rs · h² · r_vec / |r|⁵        where  h = |r_vec × v|
```

traces **exactly** the same path shape as the equation above. `h` is the
angular momentum per unit mass and stays constant along the path, so you can
compute it once when the ray is created.

Proof sketch (Binet's equation): for any central force `F(r)` per unit mass,
orbits satisfy `u'' + u = -F / (h² u²)`. Plug in `F = -(3/2) rs h² u⁴`
and you get `u'' + u = (3/2) rs u²`. ✓

### What the code does today (and why it's "almost")

`Simulation::computeAcceleration` uses

```
a = GM/r² · (1 + 1.5 · rs / r)      toward the hole
```

and then clamps the speed to c. That is Newtonian gravity plus a correction
term. Problems:

1. Newtonian gravity bends light by `2GM/(c²b)`. Real light bends by
   **`4GM/(c²b)`**, twice as much. This was Einstein's famous 1919 test.
2. The speed clamp throws away energy in an unphysical way.
3. Light does not "fall" because of a force. Its path is a geodesic. The trick
   above gives the correct shape of the path without any clamping.

**Plan:** light rays use the `h²` formula. Disk gas (matter) keeps a
force-style model, because massive particles behave differently.

## Matter orbits (the accretion disk)

For a circular orbit at radius `r`:

- Newtonian speed: `v = √(GM / r)`.
- In Schwarzschild coordinates the angular speed is (surprisingly) the same
  as Kepler's: `Ω² = GM / r³`.
- The speed a local stationary observer measures is
  `v = c · √( (rs/2) / (r − rs) )`. At the ISCO (`r = 3 rs`) this is `c/2`.
  The gas is moving at half the speed of light. That is why Doppler effects
  are so strong on real disks.

`Simulation::spawnDisk` uses `vK · √(1 + rs/(2r))`, an approximation of this.

## Useful numbers with our default mass

`G = 500, c = 1000, M = 10000` → `rs = 10`, photon sphere `15`, ISCO `30`.
The disk is spawned from `30` to `100`.
