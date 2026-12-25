#include "port/types.h"
extern "C" char* fn_80190DEC(char*, const char*);    // strcpy
// Frame clock.
struct Clock {
    S32 frame;            // +0
    U32 now, last, delta; // +4
    U32 stepMs;           // +0x10
    S32 prevMs, ms;
    F32 dt;               // +0x1c
    F32 prevTime, time;
    F32 scaledDt;         // +0x28
    F32 prevScaled, scaled;
    F32 x34, x38;
    S32 mode;             // +0x3c
    void Reset(unsigned step)
    {
        frame = 0; last = 0; stepMs = step; prevMs = 0; ms = 0; dt = (float)step * 0.001f; prevTime = 0.0f; time = 0.0f; scaledDt = (float)step * 0.001f; prevScaled = 0.0f; scaled = 0.0f; mode = 3;
    }
};
extern "C" Clock lbl_803D525C;
struct App {
    char p0[0x10];
    S32 id, x14, x18, x1c, x20;
    char name[0x80];
    S32 extra;
    char pa8[4];
};
// Init: id, name (+0x24), extra (+0xa4); resets the global frame clock (17 ms frames).
extern "C" void fn_801AB6F8(App* o, int id, const char* name, int extra)
{
    o->id = id;
    o->x1c = 0;
    o->x20 = 0;
    o->x18 = 0;
    o->x14 = 0;
    if (name) fn_80190DEC(o->name, name);
    o->extra = extra;
    lbl_803D525C.Reset(17);
}
