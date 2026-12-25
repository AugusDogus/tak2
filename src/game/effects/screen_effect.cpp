// The full screen effect of a level or a script: the picture ripples, in most of them except in a square around the
// middle, and is tinted.
#include "game/functions.h"
#include "game/screen_ripples.h"
#include "game/world.h"

// Where the middle of the effect is, in parts of the screen.
#define kCenterX 0.46f
#define kCenterY 0.5f

extern "C" {
// Starts an effect and ends the one before; 0 for none. The levels have it in LevelInfo::screenEffect, the scripts call it
// through Effect__SetFullScreenEffect. There is no effect on a split screen.
void CWorld__SetScreenEffect(int effect) {
    ScreenRipples__Stop();
    gWorld->effectTimeLeft = 0.0f;
    if (gWorld->numViews > 1) return;
    switch (effect) {
    case 0:
        return;
    case 1:
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.5f);
        gWorld->effectColor1 = 0xF0707083;
        gWorld->effectColor2 = 0x00707070;
        gWorld->effectRadius = 0.31f;
        gWorld->effectEdge = 0.15f;
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 1.0f, 0.02f));
        ScreenRipples__Add(1, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 0.8f, 0.015f));
        break;
    case 6:
        ScreenRipples__Start(21, 15, kRipple_OtherTevMode, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectRadius = 0.3f;
        gWorld->effectEdge = 0.25f;
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.0f, 0.6f, 0, 0.0f, 0.0f, 0.0f, 1, 0, new WaterSignal(kWaterSignal_Sin, 0.75f, 0.02f));
        ScreenRipples__Add(1, kCenterX, kCenterY, 0.0f, 0.6f, 0, 0.0f, 0.0f, 0.0f, 1, 0, new WaterSignal(kWaterSignal_Sin, 0.6f, 0.015f));
        break;
    case 5:
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.5f);
        gWorld->effectColor1 = 0x80303030;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectRadius = 0.3f;
        gWorld->effectEdge = 0.2f;
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.0f, 0.6f, 1, 0.0f, 0.0f, 0.0f, 1, 0, new WaterSignal(kWaterSignal_Sin, 0.75f, 0.02f));
        ScreenRipples__Add(1, kCenterX, kCenterY, 0.0f, 0.6f, 1, 0.0f, 0.0f, 0.0f, 1, 0, new WaterSignal(kWaterSignal_Sin, 0.6f, 0.015f));
        break;
    case 2:     // the dream; the only one that opens over time
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.85f);
        gWorld->effectColor1 = 0xF0505050;
        gWorld->effectColor2 = 0x20808080;
        CWorld__AnimateScreenTint(gWorld, 0.0f, 0.0f, 0.15f, 0.3f, 2.0f);
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 1.0f, 0.02f));
        ScreenRipples__Add(1, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 0.8f, 0.015f));
        break;
    case 3:
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.85f);
        gWorld->effectColor1 = 0x80502020;
        gWorld->effectColor2 = 0x20707070;
        gWorld->effectRadius = 0.31f;
        gWorld->effectEdge = 0.15f;
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 1.0f, 0.02f));
        ScreenRipples__Add(1, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 1, new WaterSignal(kWaterSignal_Sin, 0.8f, 0.015f));
        break;
    case 4:     // no movement
        ScreenRipples__Start(21, 15, kRipple_OtherFormat, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectRadius = 0.3f;
        gWorld->effectEdge = 0.15f;
        ScreenRipples__Add(0, kCenterX, kCenterY, 0.1f, 0.4f, 1, 0.0f, 0.0f, 0.0f, 1, 0, new WaterSignal(kWaterSignal_None, 1.0f, 1.0f));
        break;
    }
    CWorld__ApplyScreenTint(gWorld);
}

// Tints the screen with effectColor1 and the middle with effectColor2. The middle is a square with
// half the size effectRadius; the colours blend in an edge of the width effectEdge.
void CWorld__ApplyScreenTint(CWorld* self) {
    ScreenRipples__SetColor(self->effectColor1);
    int middle = self->effectColor2;
    float radius = self->effectRadius;
    float edge = self->effectEdge;
    ScreenRipples__BlendColor(kCenterX, kCenterY, radius, edge, middle);
}

// Changes the size of the middle over `time` seconds.
void CWorld__AnimateScreenTint(CWorld* self, float edge0, float radius0, float edge1, float radius1, float time) {
    self->effectRadiusSpeed = (radius1 - radius0) / time;
    self->effectEdge = edge0;
    self->effectTimeLeft = time;
    self->effectEdgeSpeed = (edge1 - edge0) / time;
    self->effectRadius = radius0;
}

// One step of that change.
void CWorld__UpdateScreenTint(CWorld* self, float dt) {
    if (self->effectTimeLeft > 0.0f) {
        if (self->effectTimeLeft < dt) dt = self->effectTimeLeft;
        self->effectTimeLeft = self->effectTimeLeft - dt;
        self->effectEdge = self->effectEdgeSpeed * dt + self->effectEdge;
        self->effectRadius = self->effectRadiusSpeed * dt + self->effectRadius;
        CWorld__ApplyScreenTint(self);
    }
}

// Shows a line of the debug overlay; empty in this build.
void DebugOverlay__SetLine(int line, const char* text) {}
}
