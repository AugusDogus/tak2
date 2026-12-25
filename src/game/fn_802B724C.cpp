// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x00030005,0x9200000c=0x00020003,0x92000018=0x3f7d70a4,0x9200001c=0x3c23d70a,0x92000020=0x40400000,0x92000024=0x40000000,0x92000028=0xc0000000,0x9200002c=0x43fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x001e0005,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0xc0400000,0x92000024=0xc0000000,0x92000028=0x40000000,0x9200002c=0xc3fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x0003ffff,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x44fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x00030004,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0xc9f42400
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=20 PPC_POKE=0x92000008=0x00010003,0x9200000c=0x00000002,0x92000018=0x00000000,0x9200001c=0x00000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=20 PPC_POKE=0x92000008=0x00010003,0x9200000c=0x00000000,0x92000018=0x00000000,0x9200001c=0x00000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x00000000
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
void fn_802B742C(void*, unsigned short);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
struct O {
    GP(O) next; S32 f4;
    S16 t;
    S16 s;
    U16 i;
    U16 fl;
    S32 f10, f14;
    F32 a, b, c;
    F32 da, db, dc;
};
extern "C" void fn_802B724C(O* o, int dt)
{
    if (o->fl & 2) {
        unsigned short i = o->i; if (o->s != -1) {
            o->t -= dt;
            if (o->t <= 0) { do {
                    o->t += o->s;
                    i++;
            }  while (o->t <= 0); }
        }
        fn_802B742C(o, i);
        if (o->fl & 1) {
            float f = (float)dt * 0.001f;
            o->a += o->da * f;
            if (o->a > 1.0f) o->a -= 1.0f;
            else if (o->a < 0.0f) o->a += 1.0f;
            o->b += o->db * f;
            if (o->b > 1.0f) o->b -= 1.0f;
            else if (o->b < 0.0f) o->b += 1.0f;
            o->c = WrapPi(o->c + o->dc * f);
        }
    }
}
