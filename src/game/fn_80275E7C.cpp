// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=5.0 PPC_POKE=0x92000000=0,0x920000ac=0x41200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=12.0 PPC_POKE=0x92000000=0,0x920000ac=0x41200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=30.0 PPC_POKE=0x92000000=0,0x920000ac=0x41200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=5.0 PPC_POKE=0x92000000=0,0x920000ac=0xc1200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=12.0 PPC_POKE=0x92000000=0,0x920000ac=0xc1200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=30.0 PPC_POKE=0x92000000=0,0x920000ac=0xc1200000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=5.0 PPC_POKE=0x92000000=0,0x920000ac=0x00000000,0x92000078=0x92200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=0,0x803d6c0c=0x00000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x02000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x01000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x03000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=-5.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x00000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.5 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x00000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=1.5 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x00000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=0,0x9200005c=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92100004,a4=0x92100010,f1=100.0 PPC_POKE=0x92000000=0x00040000,0x803d6c08=1,0x803d6c0c=0x00000000,0x92000078=0x92200000,0x92200000=0,0x92200004=0x92300000,0x92200008=0x3f800000,0x9220000c=0x40a00000,0x92300070=1,0x9200005c=0x40000000
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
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
extern "C" void fn_80275E7C(Obj* o, S32* idx, F32* t, Out* out, float x)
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
