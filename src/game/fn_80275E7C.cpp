#include "port/types.h"
struct Model {
    char pad[0x70];
    S32 ready;
};
struct Lods {
    GP(Model) models[2];
    F32 dist[2];
};
struct Obj {
    char pad0[2];
    U16 flags;
    char pad4[0x58];
    F32 blend;
    char pad60[0x18];
    GP(Lods) lods;
    char pad7c[0x30];
    F32 fade;
};
struct Settings {
    char pad[0x28];
    S32 useLod;
    U8 forced;
};
struct Out {
    GP(Lods) a;
    S32 b;
};
extern "C" Settings lbl_803D6BE0;
extern "C" void fn_80275E7C(Obj* o, float x, S32* idx, F32* t, Out* out)
{
    float lo, hi;
    if (o->flags & 4) {
        *t = 1.0f;
        if (lbl_803D6BE0.useLod == 0) {
            *idx = 0;
            return;
        }
        if (lbl_803D6BE0.forced) {
            *idx = lbl_803D6BE0.forced - 1;
            while (!o->lods->models[*idx]) (*idx)--;
            return;
        }
        for (int i = 0; i < 1; i++) {
            hi = o->lods->dist[i] + o->blend;
            if (!(x >= hi)) {
                *idx = i;
                lo = o->lods->dist[i] - o->blend;
                if (!(x >= lo)) {
                solid:
                    *t = 1.0f;
                    return;
                }
                if (!o->lods->models[i]->ready) goto solid;
                *t = (hi - x) / (hi - lo);
                return;
            }
        }
        *idx = 1;
        *t = 1.0f;
        return;
    }
    *idx = 0;
    if (__builtin_fabsf(o->fade) >= 0.0000001f) {
        if (o->fade > 0.0f) {
            lo = o->fade;
            if (x < lo) *t = 1.0f;
            else {
                hi = lo + 5.0f;
                if (x > hi) *t = 0.0f;
                else *t = (hi - x) / (hi - lo);
            }
        } else {
            lo = -o->fade;
            if (!(x >= lo)) *t = 0.0f;
            else {
                hi = lo + 5.0f;
                if (x > hi) *t = 1.0f;
                else *t = 1.0f - (hi - x) / (hi - lo);
            }
        }
    } else {
        *t = 1.0f;
    }
    Lods* l = o->lods;
    out->b = 0;
    out->a = l;
}
