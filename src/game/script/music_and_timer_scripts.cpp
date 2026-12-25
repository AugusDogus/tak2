// Script natives of the music, numbers that move towards a goal, the timer on the screen, and the speed and chains of an actor.
#include "game/functions.h"
#include "math/geom.h"
#include "math/mtx.h"
#include "game/actor.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/script.h"
#include "game/sound.h"
#include "game/inline/helpers.h"

// The layout uses pixels of a 512 x 448 screen, the quads parts of the screen.
#define PIXEL_WIDTH (1.0f / 512.0f)
#define PIXEL_HEIGHT (1.0f / 448.0f)

enum { kTimerQuadFlags = kQuadWhite | kQuadTint };

// Picture that swings in the lower right corner of the screen. The second image covers it from a line downwards, and the line
// sinks as the value grows.
struct GameTimer {
    F32 x, y;                           // 0x00, pixels
    F32 width, height;                  // 0x08
    F32 swingSpeed, swingAngle;         // 0x10, radians per second of the sine, radians
    F32 topAtZero, topAtOne;            // 0x18, place of the line as a share of the height
    Vec3f pivot;                        // 0x20, parts of the screen
    S32 textures;                       // 0x2C, texture database
    S32 quads[2];                       // 0x30, EffectHandles: the whole picture, the second image

    void Place(float w, float h) {
        width = w;
        height = h;
        x = 512.0f - w - 32.0f;
        y = 448.0f - h - 32.0f;
        pivot.Set((width * 0.4f + x) * PIXEL_WIDTH, (height * 0.6f + y) * PIXEL_HEIGHT, 0.0f);
        swingSpeed = 5.0f;
        swingAngle = 0.05f;
        topAtZero = 0.265625f;
        topAtOne = 0.8359375f;
    }
    void MakeQuads() {
        Mtx33 swing;
        swing.Ref().SetRotZ(sinf(gTime.prevTime * swingSpeed) * swingAngle);
        for (int i = 0; i < 2; i++) {
            Vec3f corners[4];
            Vec2f uv[4];
#ifdef WHOLE_UNIT
            GetCorners(swing, corners, uv, x, y, width, height, 0.0f);
#else
            GameTimer__GetCorners(this, &swing, corners, &uv[0].x, x, y, width, height, 0.0f);     // in device_vars.cpp
#endif
            quads[i] = EffectHandle__Create(i, 0x8000, (U16)(i + 0x1FFE), kTimerQuadFlags, corners, uv, 0, -1);
        }
    }
    // Corners and texture coordinates of the part of the picture below `top` (a share of the height), turned about the pivot.
    // The rectangle is in pixels, the corners are parts of the screen.
    void GetCorners(const Mtx33& swing, Vec3f* corners, Vec2f* uv, float x, float y, float width, float height, float top) {
        float x0 = x * PIXEL_WIDTH;
        float x1 = (x + width) * PIXEL_WIDTH;
        float y0 = (height * top + y) * PIXEL_HEIGHT;
        float y1 = (y + height) * PIXEL_HEIGHT;
        At(corners, 0).Set(x0, y0, 0.0f);
        At(corners, 1).Set(x1, y0, 0.0f);
        At(corners, 2).Set(x1, y1, 0.0f);
        At(corners, 3).Set(x0, y1, 0.0f);
        F32* t = &uv->x;
        t[0] = top; t[1] = 0.0f;
        t[2] = top; t[3] = 1.0f;
        t[4] = 1.0f; t[5] = 1.0f;
        t[6] = 1.0f; t[7] = 0.0f;
        for (int i = 0; i < 4; i++) corners[i] = (corners[i] - pivot) * swing + pivot;
    }
    void Update(float value);
};
SIZE_CHECK(GameTimer, 0x38);

extern "C" { GP(GameTimer) gTimer = 0; }     // 0 while no timer is shown

static inline float Limit(float v, float lo, float hi) {
    if (v < lo) v = lo;
    else if (v > hi) v = hi;
    return v;
}

inline void GameTimer::Update(float value) {
    Vec3f corners[4];
    Vec2f uv[4];
    Mtx33 swing;
    float top = Limit(value * (topAtOne - topAtZero) + topAtZero, topAtZero, topAtOne);
    swing.SetRotZ(sinf(gTime.prevTime * swingSpeed) * swingAngle);
    GetCorners(swing, corners, uv, x, y, width, height, 0.0f);
    EffectHandle__Update(quads[0], 0x8000, 0x1FFE, kTimerQuadFlags, corners, uv, 0);
    GetCorners(swing, corners, uv, x, y, width, height, top);
    EffectHandle__Update(quads[1], 0x8000, 0x1FFF, kTimerQuadFlags, corners, uv, 0);
}

extern "C" {
void PauseMusic(ts_Actor* ts, int thread) {
    int paused = ts_PopInt(ts, thread) != 0;
    StreamQueue__SetPaused(&gSound->music, paused);
}

// Fades the music out in a second and forgets the queued pieces.
void StopMusic() {
    StreamQueue__FadeOut(&gSound->music, 1.0f);
    StreamQueue__ClearPending(&gSound->music);
}

void QueueMusic(ts_Actor* ts, int thread) {
    int owned;
    char* name = ts_PopString(ts, thread, &owned);
    gSound->music.Queue(name, 1, 2.0f, 0.0f);
    if (owned && name) delete[] name;
}

// Arguments: speed per second, goal, value. Pushes the value moved towards the goal by one frame.
void MoveToValue(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    float goal = ts_PopFloat(ts, thread);
    float value = ts_PopFloat(ts, thread);
    float step = Abs(speed * gTime.dt);
    Approach(value, goal, step);
    ts_PushFloat(ts, thread, value);
}

// Arguments: speed per second, value.
void MoveToZero(ts_Actor* ts, int thread) {
    float speed = ts_PopFloat(ts, thread);
    float value = ts_PopFloat(ts, thread);
    float step = Abs(speed * gTime.dt);
    Approach(value, 0.0f, step);
    ts_PushFloat(ts, thread, value);
}

// Shows the timer, if it is not there yet.
void Timer__Create() {
    if (gTimer == 0) {
        GameTimer* timer = PORT_NEW(GameTimer);
        timer->Place(64.0f, 128.0f);
        timer->textures = (S32)dblLoad("fluff\\timer.dbl", 0, 0);
        EffectHandle__SelectTextureSet(timer->textures);
        timer->MakeQuads();
        gTimer = timer;
    }
}

// Argument: value, 0 to 1. The picture only swings when this is called.
void Timer__Set(ts_Actor* ts, int thread) {
    float value = Limit(ts_PopFloat(ts, thread), 0.0f, 1.0f);
    GameTimer* timer = gTimer;
    if (timer) timer->Update(value);
}

void Timer__Destroy() {
    GameTimer* timer = gTimer;
    if (timer) {
        S32* quad = timer->quads;
        for (int i = 0; i < 2; i++) EffectHandle__Release(*quad++);
        delete timer;
        gTimer = 0;
    }
}

// Arguments: z, y, x, actor.
void CActor__SetVelocity(ts_Actor* ts, int thread) {
    float z = ts_PopFloat(ts, thread);
    float y = ts_PopFloat(ts, thread);
    float x = ts_PopFloat(ts, thread);
    ((CActor*)ts_PopInt(ts, thread))->vel.Set(x, y, z);
}

// Pushes z, y and x.
void CActor__GetVelocity(ts_Actor* ts, int thread) {
    Vec3f& vel = ((CActor*)ts_PopInt(ts, thread))->vel;
    ts_PushFloat(ts, thread, vel.z);
    ts_PushFloat(ts, thread, vel.y);
    ts_PushFloat(ts, thread, vel.x);
}

// Switches the chains of the actor that runs the script on or off.
void CActor__ChainsActive(ts_Actor* ts, int thread) {
    int active = ts_PopInt(ts, thread);
    BoneChainSet* chains = ts->actorInfo.actor->chains;
    if (chains) {
        if (active) BoneChainSet__ActivateAll(chains);
        else BoneChainSet__DeactivateAll(chains);
    }
}
}

#undef PIXEL_WIDTH
#undef PIXEL_HEIGHT
