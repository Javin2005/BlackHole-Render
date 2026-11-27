# Goal tree

**Goal:** a realistic, real-time black hole: lensed stars, glowing plasma
spinning around the hole. And understanding every line of code and every
formula behind it.

Owner tags: **You** = you write it (Claude explains and reviews),
**Claude** = mechanical work, **Together** = Claude sets up the skeleton, you fill it in.

```
Realistic real-time black hole
├── 1. Clean foundation ............................................ DONE
│   ├── Git history in English, stale branches removed ......... Claude ✓
│   ├── Code, UI text and docs translated ...................... Claude ✓
│   ├── .gitignore, CMake, README fixed ........................ Claude ✓
│   └── Notes folder + project map ............................. Claude ✓
├── 2. Fix & refactor .............................................. NEXT
│   ├── Fix the bugs in notes/known-bugs.md ....................... You
│   ├── One shared gravity module (no duplicate code) ............. You
│   ├── Split Photon → LightRay + PlasmaParticle ............. Together
│   ├── Simulation = physics only; Renderer is a class; App owns both  Together
│   └── Fixed physics timestep .................................... You
├── 3. Correct physics
│   ├── Exact light bending: a = −1.5·rs·h²·r/|r|⁵ ................. You
│   ├── Check: a ray at 1.5 rs orbits; far rays bend by 2rs/b ..... You
│   └── Disk gas: correct circular orbit speeds, ISCO edge ........ You
├── 4. Controls & settings
│   ├── Frame-rate independent movement ........................... You
│   ├── Right-drag mouse look + orbit camera around the hole ...... You
│   ├── Settings panel (raygui): mass, photons, sub-steps,
│   │   trail length, ray-trace resolution, toggles .......... Together
│   └── Save / load settings ...................................... You
├── 5. Stars
│   ├── Spectral classes with real frequencies, blackbody colors .. You
│   ├── Brightness distribution + Milky Way band .................. You
│   └── Same star field in both views, lensed by the ray tracer Together
├── 6. 10 000 photons at 60 FPS
│   ├── Frame timer in the HUD (measure first) .................... You
│   ├── Trails: one point per frame, GPU vertex buffer ....... Together
│   ├── Hot/cold data split or Structure of Arrays ................ You
│   ├── Parallel physics with std::thread ......................... You
│   └── Thread pool + multithreaded CPU ray tracer ................ You
├── 7. Realistic renderer (GPU)
│   ├── GLSL basics: a full-screen shader in raylib .......... Together
│   ├── Port the ray tracer to a fragment shader .................. You
│   ├── Disk: blackbody temperature, Doppler beaming, redshift .... You
│   ├── Volumetric plasma: noise, differential rotation,
│   │   emission + absorption ................................ Together
│   └── Bloom and tone mapping ............................... Together
└── 8. Later: a star torn apart (maybe its own project)
    ├── Tidal radius r_t ≈ R★ · (M_bh / M★)^(1/3)
    ├── Star as a self-gravitating particle cloud
    └── Debris stream falling back onto the disk
```

Each branch gets a notes file *before* its code is written.
