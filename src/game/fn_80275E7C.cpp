#include "port/types.h"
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
struct Sub { char pad[0x70]; S32 f70; };
struct O { char pad[2]; U16 fl; char pad2[0x5c - 4]; F32 f5c; char pad3[0x78 - 0x60]; GP(GP(Sub)) arr; char pad4[0xac - 0x7c]; F32 fac; };
struct G { char pad[0x28]; S32 f28; unsigned char f2c; };
struct Out { GP(GP(Sub)) a; S32 b; };
extern "C" {
extern G lbl_803D6BE0;
extern const F32 lbl_80383224[];
extern const F32 lbl_80383228[];
extern const F32 lbl_8038322C[];
extern const F32 lbl_80383230[];
}
extern "C" void fn_80275E7C(O* o, S32* idx, F32* t, Out* out, float x)
{
    if (o->fl & 4) {
        *t = lbl_80383224[0];
        if (lbl_803D6BE0.f28 == 0) {
            *idx = 0;
            return;
        }
        int n = lbl_803D6BE0.f2c;
        if (n != 0) {
            n = n - 1;
            *idx = n;
            if (((S32*)o->arr)[n] != 0)
                return;
            do {
                n = *idx - 1;
                *idx = n;
            } while (((S32*)o->arr)[n] == 0);
            return;
        }
        float k = lbl_80383224[0];
        float tt = o->f5c;
        F32* p = (F32*)o->arr + 2;
        int off = 0;
        int r = 0;
        do {
            float e = *p + tt;
            p++;
            if (!(x >= e)) {
                *idx = 0;
                F32* a = (F32*)o->arr;
                float lo = *(F32*)((char*)(a + 2) + off) - o->f5c;
                if (!(x >= lo)) {
                    *t = k;
                    return;
                }
                if (((GP(Sub)*)a)[off / 4]->f70 == 0) {
                    *t = k;
                    return;
                }
                *t = (e - x) / (e - lo);
                return;
            }
            off += 4;
            r++;
        } while (r <= 0);
        *idx = 1;
        *t = lbl_80383224[0];
        return;
    }
    *idx = 0;
    float f = o->fac;
    if (__builtin_fabsf(f) >= lbl_8038322C[0]) {
        float z = lbl_80383228[0];
        if (f > z) {
            if (x >= f) {
                float e = f + lbl_80383230[0];
                if (x > e)
                    *t = z;
                else
                    *t = (e - x) / (e - f);
            } else
                *t = lbl_80383224[0];
        } else {
            float lo = -f;
            if (!(x >= lo))
                *t = z;
            else {
                float e = lo + lbl_80383230[0];
                if (x > e)
                    *t = lbl_80383224[0];
                else
                    *t = lbl_80383224[0] - (e - x) / (e - lo);
            }
        }
    } else
        *t = lbl_80383224[0];
    out->b = 0;
    out->a = o->arr;
}
