# 05 — Ray tracing

## Why backwards?

Real light goes star → around the hole → your eye. Simulating every photon
from every star and hoping a few hit the camera is hopeless. Light paths are
reversible, so we trace **from the camera outward**: one ray per pixel, and ask
"where did this light come from?"

## Step 1: a ray direction for each pixel

For pixel `(px, py)` in a `W × H` image:

```
nx = 2·px/W − 1          // −1 (left) … +1 (right)
ny = 1 − 2·py/H          // +1 (top) … −1 (bottom), screen y points down

forward = normalize(target − position)
right   = normalize(forward × worldUp)
up      = right × forward

dir = normalize( forward + right · nx · tan(fov/2) · aspect + up · ny · tan(fov/2) )
```
`tan(fov/2)` is half the height of the image plane at distance 1 from the eye.
Code: `RayTracer::computeRayDir`.

Small optimization to try later: `forward/right/up/tanHalfFov` are the same for
every pixel. Compute them once per frame, not 57 600 times.

## Step 2: march the ray

Start at the camera with velocity `c · dir`. Step it with RK4 under gravity
(notes 03 and 04). After each step, check in this order:

1. **`dist < rs`** → the ray fell into the hole → **black**.
2. **Crossed the disk plane** (`y` changed sign relative to the hole) and the
   crossing radius is between ISCO and the outer edge → **disk color**.
3. **`dist > 4000`** → escaped → **sky color** in the direction it is now going.
4. Ran out of steps → dark fallback.

### Finding the exact disk crossing

If `y` was `y0` before the step and `y1` after, and they have opposite signs,
the crossing is a fraction `t = y0 / (y0 − y1)` of the way through the step:

```
crossing = prevPos + t · (pos − prevPos)
```
(Linear interpolation. The code currently does it with a velocity and an
extra divide by c, which is wrong. See `known-bugs.md`.)

## Step 3: why lensing just happens

Nothing in the tracer "draws a ring". Rays passing close to the hole bend, so
a ray that leaves the camera *aimed above* the hole can end up hitting the
**far side of the disk** behind it. That is the arch over the top in the
Interstellar image. Rays that pass near `1.5 rs` can loop around and produce
the thin **photon ring**. The physics produces the picture.

## Where it goes next

- Correct light equation (`h²` form from note 03).
- Real star background (note 06) instead of the hash-based dots.
- Disk color from temperature + Doppler + redshift instead of a fixed gradient.
- Volumetric plasma: instead of a flat plane, the disk is a thick cloud. Each
  step inside it adds a little emitted light and absorbs a little:
  `color += emission · density · ds`, `transmittance *= exp(−absorption · density · ds)`.
  This is where it starts to look like real swirling plasma.
- Move all of it to a GPU fragment shader: the same algorithm, one GPU thread
  per pixel, full resolution in real time.
