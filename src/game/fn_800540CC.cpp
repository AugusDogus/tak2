#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) PORT_F(T, p, off)
struct Btn { S32 held, x4; };
struct Pad { char p0[4]; S32 dirv; Btn btn[18]; char p94[0x98 - 0x98]; F32 axes[17]; S32 connected; };
struct Rec {
    GP(Pad) pad;
    F32 x, y, mag;
    char filter[0x10];
    S32 ax, ay, az;
    S32 disabled;
    char p30[0xb4 - 0x30];
    S32 dir;
    char pb8[0x16c - 0xb8];
    S32 out[18];
    char p1b4[0x200 - 0x1b4];
    char fx[0xc], fy[0xc], fz[0xc];
};
extern "C" {
void fn_80054934(void*);                // reset a filter
float fn_8005498C(void*, float);        // step a filter
void fn_80054954(void*, float);
}
static inline float Axis(Pad* p, int i) { return p->connected ? (float)p->axes[i] : 0.0f; }

// Per-frame stick processing for one record: read the axes (or synthesise them from the
// direction buttons), compute the magnitude, and latch the pressed buttons.
extern "C" void fn_800540CC(Rec* r) {
    if (!r->pad) return;
    r->x = Axis(r->pad, r->ax);
    if (r->x != 0.0f) {
        fn_80054934(r->fx);
    } else if (!r->disabled) {
        Btn* b = (Btn*)((char*)r->pad + 4);
        float d;
        if (b[1].held == b[3].held) d = 0.0f;
        else if (b[1].held && r->x > -0.1f) d = -1.0f;
        else if (r->x < 0.1f) d = 1.0f;
        r->x = fn_8005498C(r->fx, d);
    }
    r->y = Axis(r->pad, r->ay);
    if (r->y != 0.0f) {
        fn_80054934(r->fy);
    } else if (!r->disabled) {
        Btn* b = (Btn*)((char*)r->pad + 4);
        float d;
        if (b[4].held == b[2].held) d = 0.0f;
        else if (b[2].held && r->y > -0.1f) d = -1.0f;
        else if (r->y < 0.1f) d = 1.0f;
        r->y = fn_8005498C(r->fy, d);
    }
    fn_80054954(r->filter, Axis(r->pad, r->az));
    if (!r->disabled) fn_80054954(r->fz, F(S32, r->pad, 0x34) ? 1.0f : 0.0f);
    r->mag = Vec3f(r->x, r->y, 0.0f).Length();
    if (r->mag > 1.0f) r->mag = 1.0f;
    int v = ((Btn*)r->pad)[r->dir].x4;
    S32* o = r->out;
    for (int i = 1; i <= 18; i++) {
        int on = 0;
        if (!((Btn*)r->pad)[i].held) on = ((Btn*)r->pad)[i].x4 == 1;
        if (on) *o = v;
        o++;
    }
}
