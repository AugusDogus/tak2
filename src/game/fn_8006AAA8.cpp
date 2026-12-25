#include "port/types.h"
// Frame clock. Mode 0 is paused, 1 slowed down (rate halved steps times), 2 sped up (rate doubled steps
// times), 3 normal. blend and rest are a factor and its complement.
struct Clock {
    char pad[0x28]; F32 rate; char pad2c[0x34 - 0x2c]; F32 blend; F32 rest; S32 mode; S32 steps;
    // Take the scaling of the current mode back.
    void Undo()
    {
        switch (mode) {
        case 0: rate = 0.017f; break;
        case 1: for (int i = 0; i < steps; i++) rate = rate * 2.0f; break;
        case 2: for (int i = 0; i < steps; i++) rate = rate * 0.5f; break;
        }
    }
    void Enter(int m, int n = 0)
    {
        switch (m) {
        case 3: mode = 3; break;
        case 0: mode = 0; rate = 0.0f; break;
        case 1:
        case 2:
            mode = m;
            steps = n;
            if (m == 1) { for (int i = 0; i < steps; i++) rate = rate * 0.5f; }
            else { for (int i = 0; i < steps; i++) rate = rate * 2.0f; }
            break;
        }
    }
    void SetBlend(float b)
    {
        if (b > 1.0f) blend = 1.0f;
        else if (b < 0.0f) blend = 0.0f;
        else blend = b;
        rest = 1.0f - blend;
    }
};
extern "C" Clock gTime;
struct World { char pad[0x3fc]; F32 speed; F32 blend; F32 curSpeed; F32 curBlend; };

// Apply a requested game speed (+0x3fc, current +0x404): snap to a power of two between 1/16 and
// 16 (or pause below 1/32) and set the clock accordingly; then apply a requested blend factor
// (+0x400, current +0x408) clamped to [0, 1] (owns its literals).
extern "C" void fn_8006AAA8(World* o)
{
    if (o->speed != o->curSpeed) {
        if (o->speed < 0.03125f) { Clock* c = &gTime; c->Undo(); c->Enter(0); o->curSpeed = 0.0f; }
        else if (o->speed < 0.09375f) { Clock* c = &gTime; c->Undo(); c->Enter(1, 4); o->curSpeed = 0.0626f; }
        else if (o->speed < 0.1875f) { Clock* c = &gTime; c->Undo(); c->Enter(1, 3); o->curSpeed = 0.125f; }
        else if (o->speed < 0.375f) { Clock* c = &gTime; c->Undo(); c->Enter(1, 2); o->curSpeed = 0.25f; }
        else if (o->speed < 0.75f) { Clock* c = &gTime; c->Undo(); c->Enter(1, 1); o->curSpeed = 0.5f; }
        else if (o->speed < 1.5f) { Clock* c = &gTime; c->Undo(); c->Enter(3); o->curSpeed = 1.0f; }
        else if (o->speed < 3.0f) { Clock* c = &gTime; c->Undo(); c->Enter(2, 1); o->curSpeed = 2.0f; }
        else if (o->speed < 6.0f) { Clock* c = &gTime; c->Undo(); c->Enter(2, 2); o->curSpeed = 4.0f; }
        else if (o->speed < 12.0f) { Clock* c = &gTime; c->Undo(); c->Enter(2, 3); o->curSpeed = 8.0f; }
        else { Clock* c = &gTime; c->Undo(); c->Enter(2, 4); o->curSpeed = 16.0f; }
        o->speed = o->curSpeed;
    }
    if (o->blend != o->curBlend) {
        Clock* c = &gTime;
        c->SetBlend(o->blend);
        o->blend = o->curBlend = c->blend;
    }
}
