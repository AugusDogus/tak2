// The full screen effect of a level or a script: the picture ripples, except in a square around the middle, and is tinted.
#define OWNS_8006B2F0
#include "game/functions.h"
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
        fn_8002E950(this, kind, frequency, amplitude);
    }
};
SIZE_CHECK(ScreenWave, 0x14);

// Where the middle of the effect is, in parts of the screen.
#define kCenterX 0.46f
#define kCenterY 0.5f

extern "C" {
void fn_8006E0C8(CWorld* self);
void fn_8006E118(CWorld* self, float edge0, float radius0, float edge1, float radius1, float time);

// Adds a ripple of the points along an axis (0: x, 1: y). It is full within radius of the center and fades out over edge;
// outside: the other way round. attack, hold and decay of 0 keep it running. scatter: each point has a phase of its own,
// otherwise the phase follows the position. layer 1 is drawn with the last frame.
int AddRipple(int axis, int outside, float x, float y, float radius, float edge, float attack, float hold, float decay,
              int scatter, int layer, ScreenWave* wave) asm("fn_802F8F3C");

// Starts an effect and ends the one before; 0 for none. The levels have it in LevelInfo::screenEffect, the scripts call it
// through Effect__SetFullScreenEffect. There is no effect on a split screen.
void fn_8006DB70(int effect) {
    fn_802F8504();
    gWorld->effectTimeLeft = 0.0f;
    if (gWorld->numViews > 1) return;
    switch (effect) {
    case 0:
        return;
    case 1:
        fn_802F8128(21, 15, 0, 0.5f);
        gWorld->effectColor1 = 0xF0707083;
        gWorld->effectColor2 = 0x00707070;
        gWorld->effectY = 0.31f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 6:
        fn_802F8128(21, 15, 3, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.25f;
        AddRipple(0, 0, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.75f, 0.02f));
        AddRipple(1, 0, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.6f, 0.015f));
        break;
    case 5:
        fn_802F8128(21, 15, 0, 0.5f);
        gWorld->effectColor1 = 0x80303030;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.2f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.75f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.0f, 0.6f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kSine, 0.6f, 0.015f));
        break;
    case 2:     // the dream; the only one that opens over time
        fn_802F8128(21, 15, 0, 0.85f);
        gWorld->effectColor1 = 0xF0505050;
        gWorld->effectColor2 = 0x20808080;
        fn_8006E118(gWorld, 0.0f, 0.0f, 0.15f, 0.3f, 2.0f);
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 3:
        fn_802F8128(21, 15, 0, 0.85f);
        gWorld->effectColor1 = 0x80502020;
        gWorld->effectColor2 = 0x20707070;
        gWorld->effectY = 0.31f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 1.0f, 0.02f));
        AddRipple(1, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 1, new ScreenWave(ScreenWave::kSine, 0.8f, 0.015f));
        break;
    case 4:     // no movement
        fn_802F8128(21, 15, 4, 0.5f);
        gWorld->effectColor1 = 0x80808080;
        gWorld->effectColor2 = 0x00808080;
        gWorld->effectY = 0.3f;
        gWorld->effectX = 0.15f;
        AddRipple(0, 1, kCenterX, kCenterY, 0.1f, 0.4f, 0.0f, 0.0f, 0.0f, 1, 0, new ScreenWave(ScreenWave::kNone, 1.0f, 1.0f));
        break;
    }
    fn_8006E0C8(gWorld);
}

// Tints the screen with effectColor1 and the middle with effectColor2. effectY is the radius of the middle, effectX the width
// of the edge in which the colours blend.
void fn_8006E0C8(CWorld* self) {
    fn_802F8DF4(self->effectColor1);
    int middle = self->effectColor2;
    float radius = self->effectY;
    float edge = self->effectX;
    fn_802F8990(kCenterX, kCenterY, radius, edge, middle);
}

// Changes the size of the middle over time seconds.
void fn_8006E118(CWorld* self, float edge0, float radius0, float edge1, float radius1, float time) {
    self->effectSpeedY = (radius1 - radius0) / time;
    self->effectX = edge0;
    self->effectTimeLeft = time;
    self->effectSpeedX = (edge1 - edge0) / time;
    self->effectY = radius0;
}

// One step of that change.
void fn_8006E140(CWorld* self, float dt) {
    if (self->effectTimeLeft > 0.0f) {
        if (self->effectTimeLeft < dt) dt = self->effectTimeLeft;
        self->effectTimeLeft = self->effectTimeLeft - dt;
        self->effectX = self->effectSpeedX * dt + self->effectX;
        self->effectY = self->effectSpeedY * dt + self->effectY;
        fn_8006E0C8(self);
    }
}

// Shows a line of the debug overlay; empty in this build.
void fn_8006E1B8(int line, const char* text) {}
}
