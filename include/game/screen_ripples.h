#ifndef GAME_SCREEN_RIPPLES_H
#define GAME_SCREEN_RIPPLES_H
// The full screen ripple effect (ScreenRipples__*): the picture of the screen is drawn again on a grid whose texture
// coordinates are moved by waves.
#include "port/types.h"
#include "game/check.h"
#include "game/ring.h"
#include "game/water.h"

// A wave that moves the texture coordinates of the grid along one axis, inside or outside a square window. All lengths are
// parts of the screen. Name descriptive.
struct ScreenRipple {
    F32 attack, hold, decay;        // seconds, 0 once they are over
    S32 unk_0C, unk_10;
    F32 time;                       // 0x14, in the current phase
    F32 level;                      // 0x18, 0..1
    F32 x, y;                       // 0x1C, center of the window
    F32 radius;                     // 0x24, half its size
    F32 falloff;                    // 0x28, 1 / width of its edge
    S32 outside;                    // 0x2C, the wave is outside the window
    GP(WaterSignal) wave;           // 0x30, owned
    S32 scatter;                    // 0x34, each point has a phase of its own, otherwise the phase follows the position
    S32 permanent;                  // 0x38, without attack, hold and decay

    ScreenRipple(int outside_, int scatter_, WaterSignal* wave_, float x_, float y_, float radius_, float edge, float attack_,
                 float hold_, float decay_)
    {
        x = x_;
        y = y_;
        radius = radius_;
        falloff = 1.0f / edge;
        outside = outside_;
        wave = wave_;
        scatter = scatter_;
        attack = attack_;
        hold = hold_;
        decay = decay_;
        if (attack_ == 0.0f && hold_ == 0.0f && decay_ == 0.0f) permanent = 1;
        else permanent = 0;
        level = 1.0f;
        time = 0.0f;
    }
    ~ScreenRipple() { delete wave; }

    // One step of the attack, the hold and the decay; 0 when it is over.
    int Update(float dt)
    {
        time += dt;
        if (permanent) return 1;
        if (!(time <= attack) && !(attack <= 0.0f)) {
            time = time - attack;
            attack = 0.0f;
        } else if (attack == 0.0f && !(time <= hold) && !(hold <= 0.0f)) {
            time = time - hold;
            hold = 0.0f;
        }
        if (!(attack <= 0.0f)) {
            level = 1.0f - (attack - time) / attack;
        } else if (!(hold <= 0.0f)) {
            level = 1.0f;
        } else {
            level = (decay - time) / decay;
            if (time > decay) return 0;
        }
        return 1;
    }
};
SIZE_CHECK(ScreenRipple, 0x3C);
OFFSET_CHECK(ScreenRipple, time, 0x14);
OFFSET_CHECK(ScreenRipple, wave, 0x30);

// The ripples of one layer.
struct RippleLayer {
    RingRef<ScreenRipple> x, y;
};
SIZE_CHECK(RippleLayer, 0x10);

// How the first layer is drawn, the third argument of ScreenRipples__Start. All of them draw the captured screen.
enum RippleMode {
    kRipple_Plain = 0,
    kRipple_InvertBefore = 1,       // the grid is drawn before the capture too, with the default texture and an inverse blend
    kRipple_InvertAfter = 2,        // the same after the capture
    kRipple_OtherTevMode = 3,
    kRipple_OtherFormat = 4         // the screen is captured in another format
};

extern "C" {
extern RingRef<ScreenRipple> gScreenRipples[2][2];    // [layer][axis]; layer 1 is drawn with the last frame
}

#endif
