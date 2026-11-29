#pragma once


#include "raylib.h"
#include "BlackHole.hpp"
#include <vector>


class RayTracer {
public:
    static constexpr int RENDER_H = 180;

    static constexpr int MAX_STEPS = 500;
    static constexpr float STEP_SIZE = 0.8f;

    RayTracer();
    ~RayTracer();


    void render(const Camera3D& camera, const BlackHole& bh);

    const Texture2D& getTexture() const { return texture_; }

    void uploadTexture();

private:
    Image image_;
    Texture2D texture_;
    bool textureReady_ = false;
    int renderW_ = 320;

    void resizeToWindow();

    Color tracePixel(int px, int py, const Camera3D& camera, const BlackHole& bh) const;

    Vector3 computeRayDir(int px, int py, const Camera3D& camera) const;


    // Duplicate of Simulation::computeAcceleration so the ray tracer can run on its own.
    // TODO: extract into a shared physics module.
    Vector3 computeAcceleration(Vector3 pos, const BlackHole& bh, double h2) const;

    Color skyColor(Vector3 direction) const;

    Color diskColor(Vector3 pos, const BlackHole& bh) const;

};

