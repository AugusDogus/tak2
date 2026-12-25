#include "math/plain_calls.h"
#include "port/types.h"
#include "math/vec.h"
struct Actor { char pad[0x34]; Vec3f pos; Mtx33 rot; const Vec3f& Pos() const { return pos; } const Mtx33& Rot() const { return rot; } };
struct Script { char pad[0xc8]; GP(Actor) self; };
extern "C" {
extern F32 lbl_80406F88;               // degrees -> radians
extern Vec3f lbl_803BEC24[4];          // corner offsets
extern S32 lbl_80405B54;               // their init guard
char* ts_PopString(Script*, void*, S32*);
float ts_PopFloat(Script*, void*);
char* fn_801D5A28(const char*);        // object by name
float sinf(float);              // sinf
void fn_80205680(Actor*, float);       // set yaw
void fn_80200884(void*, Vec3f*);
}

static inline float Rad(float d) { return lbl_80406F88 * d; }

// Script: sway the caller's yaw by 5 degrees * sin(arg4 / 2), then move the four objects named
// by args 0-3 to the caller's corner points (+-1.8, 0, +-1) in its local frame.
extern "C" void HangingBridge__Advance(Script* a, void* b)
{
    S32 own[4];
    char* names[4];
    names[0] = ts_PopString(a, b, &own[0]);
    names[1] = ts_PopString(a, b, &own[1]);
    names[2] = ts_PopString(a, b, &own[2]);
    names[3] = ts_PopString(a, b, &own[3]);
    float t = ts_PopFloat(a, b);
    Actor* self = a->self;
    fn_80205680(self, sinf(t * 0.5f) * Rad(5.0f));
    int i;
    for (i = 0; i < 4; i++) {
        char* o = fn_801D5A28(names[i]);
        if (o) {
            // function-level static table
            if (!lbl_80405B54) {
                lbl_80405B54 = 1;
                Vec3f* v = lbl_803BEC24;
                v->Set(1.8f, 0.0f, -1.0f);
                v++;
                v->Set(1.8f, 0.0f, 1.0f);
                v++;
                v->Set(-1.8f, 0.0f, -1.0f);
                v++;
                v->Set(-1.8f, 0.0f, 1.0f);
            }
            Vec3f p = self->Pos() + lbl_803BEC24[i] * self->Rot();
            fn_80200884(o, &p);
        }
    }
    for (i = 0; i < 4; i++) {
        if (own[i] && names[i]) delete[] names[i];
    }
}
