// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Btn { S32 state, next; };
// Pad button table: per button the state of the last frame and the current one, so the current states
// start one word into the table.
struct Pad {
    union {
        Btn last[19];                       // .state: last frame
        struct { S32 first; Btn btn[18]; S32 p94; } now;   // .state: this frame
    };
    F32 axes[17];
    S32 connected;
    int Was(int m) { return last[m].state; }
    int Now(int m) { return now.btn[m].state; }
    int Pressed(int m) { int on = 0; if (!Was(m)) on = Now(m) == 1; return on; }
    float Axis(int i) { return connected ? (float)axes[i] : 0.0f; }
};
struct Rec {
    GP(Pad) pad;
    F32 x, y, mag;
    char filter[0x10];
    S32 ax, ay, az;
    S32 disabled;
    char p30[0xb4 - 0x30];
    S32 dir;
    char pb8[0x168 - 0xb8];
    S32 latch[26];
    char p1d0[0x200 - 0x1d0];
    char fx[0xc], fy[0xc], fz[0xc];
};
extern "C" {
void fn_80054934(void*);                // reset a filter
float fn_8005498C(void*, float);        // step a filter
void fn_80054954(void*, float);
}

// Per-frame stick processing for one record: read the axes (or synthesise them from the
// direction buttons), compute the magnitude, and latch the pressed buttons.
extern "C" void fn_800540CC(Rec* r) {
    if (!r->pad) return;
    r->x = r->pad->Axis(r->ax);
    if (r->x != 0.0f) {
        fn_80054934(r->fx);
    } else if (!r->disabled) {
        Btn* b = r->pad->now.btn;
        float d;
        if (b[1].state == b[3].state) d = 0.0f;
        else if (b[1].state && r->x > -0.1f) d = -1.0f;
        else if (r->x < 0.1f) d = 1.0f;
        r->x = fn_8005498C(r->fx, d);
    }
    r->y = r->pad->Axis(r->ay);
    if (r->y != 0.0f) {
        fn_80054934(r->fy);
    } else if (!r->disabled) {
        Btn* b = r->pad->now.btn;
        float d;
        if (b[4].state == b[2].state) d = 0.0f;
        else if (b[2].state && r->y > -0.1f) d = -1.0f;
        else if (r->y < 0.1f) d = 1.0f;
        r->y = fn_8005498C(r->fy, d);
    }
    float z = r->pad->Axis(r->az);
    fn_80054954(r->filter, z);
    if (!r->disabled) {
        float f = r->pad->Now(6) ? 1.0f : 0.0f;
        fn_80054954(r->fz, f);
    }
    r->mag = Vec3f(r->x, r->y, 0.0f).Length();
    if (r->mag > 1.0f) r->mag = 1.0f;
    int v = r->pad->Now(r->dir);
    for (int i = 1; i <= 18; i++) {
        if (r->pad->Pressed(i)) r->latch[i] = v;
    }
}
