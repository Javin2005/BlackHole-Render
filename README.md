# BlackHole-Render

![Demo](demo.gif)

A real-time black hole simulation written in C++17 with [raylib](https://www.raylib.com/).
Light rays bend around a Schwarzschild black hole, an accretion disk orbits it, and an
optional CPU ray tracer renders gravitational lensing.

## Requirements

- A C++17 compiler (GCC, Clang)
- CMake 3.10+
- raylib 5.x (`brew install raylib`, or your distro's package / a build from source)

## Build and run

```sh
cmake -S . -B build            # Release build by default
cmake --build build -j
./build/blackhole3d
```

`./watch_project.sh` rebuilds and restarts the app on every file change (needs `entr`).

## Controls (3D)

| Key | Action |
|---|---|
| W A S D | Move the camera |
| Q / E | Move down / up |
| Left Shift | Move faster |
| L + mouse | Look around |
| Mouse wheel | Zoom (field of view) |
| Left click | Fire a photon from the camera |
| G | Spawn accretion disk particles |
| Up / Down | Increase / decrease black hole mass |
| T | Toggle ray tracing |
| Space | Clear all photons |
| R | Reset the camera |
| F | Toggle fullscreen |

## Project layout

```
include/3d, src/3d   3D simulation (built by CMake)
include/2d, src/2d   original 2D prototype (not built yet)
docs/                roadmap
```
