#include "port/types.h"
#include "math/vec.h"
extern "C" {
int Sfx_Play3D(const char*, char*, float, float, S32*);   // looping sound on an object (handle out)
void SfxLoop_Stop(S32*);                  // stop a sound handle
int Emitter__Activate(S32);                    // start an effect
int Emitter__Deactivate(S32);                    // stop an effect
int Emitter__IsActive(S32);                    // is an effect running
}
struct Geyser {
    char p0[0x34];
    Vec3f pos;
    char p40[0x41c - 0x40];
    S32 active;
    S32 splash, steam;       // effects: top and base
    char p428[0x448 - 0x428];
    S32 sound;
    char p44c[0x458 - 0x44c];
    F32 bottomTime;
    F32 speed, maxSpeed, accel;
    F32 topTime;
    F32 height;
    F32 top;
    F32 timer;
    S32 phase;

    void EffectOff(S32& fx) { if (fx && Emitter__IsActive(fx)) Emitter__Deactivate(fx); }
    void EffectOn(S32& fx) { if (fx && !Emitter__IsActive(fx)) Emitter__Activate(fx); }
    void Accelerate(float dt) { if (!(speed >= maxSpeed)) speed += accel * dt; else speed = maxSpeed; }
};
// Rising platform cycle (height pos.y between `top` and `top - height`; phase clock `timer`): 0 waits at the bottom
// with sound and both effects off, 1 rises with the sound and effects on, 2 waits at the top with the first effect
// off, 3 sinks. An inactive platform is held at the bottom in phase 0.
extern "C" void fn_800AD1FC(Geyser* o, float dt)
{
    o->timer += dt;
    if (!o->active) {
        o->phase = 0;
        o->pos.y = o->top - o->height;
        o->timer = 0.0f;
    }
    switch (o->phase) {
    case 0:
        SfxLoop_Stop(&o->sound);
        o->EffectOff(o->steam);
        o->EffectOff(o->splash);
        if (o->timer >= o->bottomTime) {
            o->phase = 1;
            o->timer = 0.0f;
            o->speed = 0.0f;
        }
        break;
    case 1: {
        if (!o->sound)
            Sfx_Play3D("wtrgeyser1_L", (char*)o, 1.0f, 0.0f, &o->sound);
        o->EffectOn(o->steam);
        o->EffectOn(o->splash);
        o->Accelerate(dt);
        Vec3f& pos = o->pos;
        if (!(pos.y >= o->top)) {
            pos.y += o->speed * dt;
        } else {
            o->phase = 2;
            pos.y = o->top;
            o->timer = 0.0f;
        }
        break;
    }
    case 2:
        o->EffectOff(o->steam);
        if (o->timer >= o->topTime) {
            o->phase = 3;
            o->timer = 0.0f;
            o->speed = 0.0f;
        }
        break;
    case 3: {
        o->Accelerate(dt);
        Vec3f& pos = o->pos;
        float bottom = o->top - o->height;
        if (!(pos.y <= bottom)) {
            pos.y -= o->speed * dt;
        } else {
            o->phase = 0;
            pos.y = bottom;
            o->timer = 0.0f;
        }
        break;
    }
    }
}
