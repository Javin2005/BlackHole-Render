# 06 — Color: Doppler shift, gravitational redshift, beaming

## Relativistic Doppler shift

A source moving toward you with speed `β = v/c` (along the line of sight)
appears at a higher frequency:

```
f_observed / f_emitted = D = √( (1 + β) / (1 − β) )      β > 0 toward you
```
`D > 1` → bluer, `D < 1` → redder. Code: `Renderer::computeColor` computes
the radial velocity toward the camera and this `D`.

For motion at an angle, the general form is
`D = 1 / ( γ · (1 − β·cosθ) )` with `γ = 1/√(1 − β²)` and `θ` the angle between
the velocity and the direction to the observer.

## Gravitational redshift

Light climbing out of the hole's gravity loses energy. Emitted at radius `r`
and seen far away:

```
f_observed / f_emitted = √(1 − rs / r)
```
At `r = rs` this is 0: light from the horizon is infinitely redshifted.

## Combined shift

```
g = D · √(1 − rs/r)
```
The code calls this `shift`.

## Beaming: it's not only the color

A moving source also gets **brighter** toward you. Observed intensity scales
roughly as `g³` to `g⁴`. On a real disk the side rotating toward you is
*much* brighter than the other side. That lopsided glow is the single most
recognizable feature of a realistic black hole render. We should add it.

## Color from temperature (blackbody)

Hot things glow with a color set by their temperature `T`:

| T (kelvin) | Color | Example |
|---|---|---|
| 3 000 | deep orange-red | M-type star |
| 5 800 | yellow-white | the Sun (G-type) |
| 10 000 | white-blue | A-type star (Vega) |
| 30 000 | blue | O-type star |

A shift `g` simply scales the temperature: `T_seen = g · T_emitted`. So the
cleanest pipeline is: compute `T`, multiply by `g`, convert to RGB with a
blackbody approximation (Planck's law integrated against the RGB curves, or
a small lookup table).

## Disk temperature

A thin accretion disk (Shakura–Sunyaev model) is hottest just outside the ISCO:

```
T(r) ∝ r^(−3/4) · (1 − √(r_in / r))^(1/4)
```
Feed that into the blackbody color to get a disk that is white-blue on the
inside and orange-red outside, with physics deciding the gradient instead of
hand-picked colors (`RayTracer::diskColor` today).

## Stars

Realistic star fields:

- **Color:** pick a spectral class with realistic frequencies (M stars are ~75%
  of all stars, O stars are 0.00003%), then blackbody color from its temperature.
- **Brightness:** most stars are faint. Use a power-law / magnitude distribution
  so a few are bright and many are dim.
- **Milky Way band:** more (and fainter) stars near one great circle.
- Optional: a real catalog (e.g. the HYG database) for actual constellations.
