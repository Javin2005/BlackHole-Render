# Todo

### Phase 1: The foundation (2D motion)

- [x] **Create a `Photon` struct:** a particle with `Vector2 position` and `Vector2 velocity`.
- [x] **Create a main loop:** in `main.cpp`, draw a black circle in the center (the black hole) and a small white dot (the photon).
- [x] **Constant velocity:** move the photon in a straight line across the screen: `pos.x += vel.x; pos.y += vel.y;`.
- [x] **Memory handling:** remove or deactivate the photon when it leaves the screen.

### Phase 2: Newtonian gravity (warm-up)

- [x] **Compute the distance:** compute the distance $r$ between the photon and the center.
- [x] **Implement $1/r^2$:** compute a force pulling the photon toward the center. The closer it is, the stronger the pull.
- [x] **Update the velocity:** the force changes the photon's *velocity*, which in turn changes its *position*.
- [x] **Result:** the photon should now bend its path around the circle when it passes close by.

### Phase 3: Runge-Kutta (accuracy)
In physics simulations `pos += vel` is not enough: particles drift off course because of accumulated integration error.
- [ ] **Learn the RK4 algorithm:** the standard method for computing motion much more accurately.
- [ ] **Implement RK4:** write a function that takes the current state and computes the next one with higher precision. This is the heart of every serious simulation.

### Phase 4: General relativity (the real deal)
Replace Newton's math with Einstein's.
- [ ] **Schwarzschild radius ($R_s$):** compute where the event horizon is. A photon inside this radius should be drawn black or removed (light cannot escape).
- [ ] **The geodesic equation:** the hard math. Code the equation for how light bends in the Schwarzschild metric.
- [ ] **Light bending:** light that passes very close to the black hole should now be able to loop around it before escaping (or falling in).

### Phase 5: Ray tracing (the visual breakthrough)
To make it look real we cannot just fire particles from the side.
- [ ] **Backward ray tracing:** shoot rays *from the camera* (one per screen pixel) out into space.
- [ ] **Star background:** if a ray escapes to infinity, give it the color of the sky behind it (e.g. a star map texture).
- [ ] **Gravitational lensing:** rays bent around the black hole show stars that are really *behind* it. This creates the iconic ring of light.

### Phase 6: Accretion disk (the Interstellar look)
- [ ] **The disk:** create a flat disk of gas particles orbiting the hole.
- [ ] **Intersection test:** if a light ray crosses the disk, color that pixel with a glowing color (e.g. orange/white).
- [ ] **Doppler shift:** (bonus) make one side of the disk bluer and brighter and the other redder, because the gas moves toward/away from us.
