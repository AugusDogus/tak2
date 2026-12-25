// The full screen effect of a level or a script: the picture ripples, except in a square around the middle, and is tinted.
#include "game/functions.h"
#include "game/screen_ripples.h"
#include "game/world.h"

// Wave that moves the points of the picture. DistortionWave in level/minigame_and_rift_scripts.cpp is the same class.
struct ScreenWave {
    enum Kind { kNone = 0, kSine = 1 };

    S32 kind;
    F32 frequency;
    F32 amplitude;                      // part of the screen
    GP(F32) table;                      // for other kinds
    F32 tableMax;

    ScreenWave(int kind, float frequency, float amplitude) {
        table = 0;
        DistortionWave__Init((WaterSignal*)this, kind, frequency, amplitude);
    }
};
SIZE_CHECK(ScreenWave, 0x14);

// Where the middle of the effect is, in parts of the screen.
#define kCenterX 0.46f
#define kCenterY 0.5f

extern "C" {
// Adds a ripple of the points along an axis (0: x, 1: y). It is full within radius of the center and fades out over edge;
// outside: the other way round. attack, hold and decay of 0 keep it running. scatter: each point has a phase of its own,
// otherwise the phase follows the position. layer 1 is drawn with the last frame.
// An alias, because these calls load the arguments in another order than those of the other files.
int AddRipple(int axis, int outside, float x, float y, float radius, float edge, float attack, float hold, float decay,
              int scatter, int layer, ScreenWave* wave) asm("ScreenRipples__Add");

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
        gWorld->effectY = 0.31f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 6:
        ScreenRipples__Start(21, 15, kRipple_OtherTevMode, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.25f;
        AddRipple(0, 0, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.75f, 0.02f));
        AddRipple(1, 0, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.6f, 0.015f));
        break;
    case 5:
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.5f);
        gWorld->effectColor1 = 0x80303030;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.2f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.75f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.6f, 0.015f));
        break;
    case 2:     // the dream; the only one that opens over time
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.85f);
        gWorld->effectColor1 = 0xF0505050;
        gWorld->effectColor2 = 0x20808080;
        CWorld__AnimateScreenTint(gWorld, 0.0f, 0.0f, 0.15f, 0.3f, 2.0f);
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 3:
        ScreenRipples__Start(21, 15, kRipple_Plain, 0.85f);
        gWorld->effectColor1 = 0x80502020;
        gWorld->effectColor2 = 0x20707070;
        gWorld->effectY = 0.31f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 4:     // no movement
        ScreenRipples__Start(21, 15, kRipple_OtherFormat, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kNone, 1.0f, 1.0f));
        break;
    }
    CWorld__ApplyScreenTint(gWorld);
}

// Tints the screen with effectColor1 and the middle with effectColor2. effectY is the radius of the middle, effectX the width
// of the edge in which the colours blend.
void CWorld__ApplyScreenTint(CWorld* self) {
    ScreenRipples__SetColor(self->effectColor1);
    int middle = self->effectColor2;
    float radius = self->effectY;
    float edge = self->effectX;
    ScreenRipples__BlendColor(kCenterX, kCenterY, radius, edge, middle);
}

// Changes the size of the middle over `time` seconds.
void CWorld__AnimateScreenTint(CWorld* self, float edge0, float radius0, float edge1, float radius1, float time) {
    self->effectSpeedY = (radius1 - radius0) / time;
    self->effectX = edge0;
    self->effectTimeLeft = time;
    self->effectSpeedX = (edge1 - edge0) / time;
    self->effectY = radius0;
}

// One step of that change.
void CWorld__UpdateScreenTint(CWorld* self, float dt) {
    if (self->effectTimeLeft > 0.0f) {
        if (self->effectTimeLeft < dt) dt = self->effectTimeLeft;
        self->effectTimeLeft = self->effectTimeLeft - dt;
        self->effectX = self->effectSpeedX * dt + self->effectX;
        self->effectY = self->effectSpeedY * dt + self->effectY;
        CWorld__ApplyScreenTint(self);
    }
}

// Shows a line of the debug overlay; empty in this build.
void DebugOverlay__SetLine(int line, const char* text) {}
}
