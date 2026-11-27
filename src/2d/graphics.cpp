#include "2d/graphics.hpp"
#include "raylib.h"
#include "2d/photon.hpp"
#include "2d/constants.hpp"
#include <cmath>
#include "raymath.h"

/** 
 * Draws a Scene(frame) of the space we see
 * @param photons - the active and inactive photons
 * @param blackHole - a blackHole object
 * 
 * */ 
void DrawScene(const std::vector<Photon>& photons, const blackHole& bh){
    BeginDrawing();
    ClearBackground(BLACK);

    DrawCircleV(bh.position, bh.eventHorizonRadius + 3, DARKGRAY);
    DrawCircleV(bh.position, bh.eventHorizonRadius, BLACK);


    BeginBlendMode(BLEND_ADDITIVE);
    for(const auto& photon : photons) {
        if(!photon.active) continue;
        

        float dist = Vector2Distance(photon.position, bh.position);
        Color renderColor = GetSpaceColor(photon.baseColor, photon.velocity, dist, bh.eventHorizonRadius);


        if (photon.historyCount > 1) {
            float maxThickness = 4.0f;


            for (int i = 0; i < photon.historyCount - 1; i++) {

                int currIdx = (photon.historyIndex - photon.historyCount + i + MAX_HISTORY) % MAX_HISTORY;
                int nextIdx = (currIdx + 1) % MAX_HISTORY;

                float t = (float)i / MAX_HISTORY;
                float thickness = maxThickness * t;
                Color tailColor = Fade(renderColor, t);
                DrawLineEx(photon.history[currIdx], photon.history[nextIdx], thickness, tailColor);

            }
            int lastIdx = (photon.historyIndex - 1 + MAX_HISTORY) % MAX_HISTORY;
            DrawLineEx(photon.history[lastIdx], photon.position, maxThickness, renderColor);

            
        }

        if(photon.body){
            DrawCircleV(photon.position, 4, renderColor);
        }
            
        
    }

    EndBlendMode();
    EndDrawing();
}


/**
 * Helper that approximates the Doppler shift and gravitational redshift.
 * We assume the viewer looks at the black hole from the side, so we check whether
 * the light is moving toward or away from the viewer (a rough approximation in 2D).
 * @param baseColor - the starting color
 * @param velocity - the photon velocity
 * @param distance - distance from the black hole
 * @param rs - Schwarzschild radius
 */
Color GetSpaceColor(Color baseColor, Vector2 velocity, float distance, float rs) {

    float speedRatio = velocity.y / (float)C;
    float brightness = -speedRatio * 0.8f;
    Color shiftedColor = baseColor;

    if (speedRatio < 0) { // moving toward us: bluer
        shiftedColor.r = (unsigned char)fmin(255, shiftedColor.r + 100 * fabs(speedRatio));
        shiftedColor.g = (unsigned char)fmin(255, shiftedColor.g + 100 * fabs(speedRatio));
        shiftedColor.b = 255; 
    } else {// moving away from us: redder
        
        shiftedColor.r = 200; 
        shiftedColor.g = (unsigned char)(shiftedColor.g * (1.0f - speedRatio));
        shiftedColor.b = (unsigned char)(shiftedColor.b * (1.0f - speedRatio));
    }


    float distFactor = distance / (rs * 4.0f); 
    if (distFactor < 1.0f) {
        shiftedColor.g = (unsigned char)(shiftedColor.g * distFactor);
        shiftedColor.b = (unsigned char)(shiftedColor.b * distFactor);
        brightness -= (1.0f - distFactor) * 0.5f;
    }

    return ColorBrightness(shiftedColor, brightness);
}