#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x00030005,0x9200000c=0x00020003,0x92000018=0x3f7d70a4,0x9200001c=0x3c23d70a,0x92000020=0x40400000,0x92000024=0x40000000,0x92000028=0xc0000000,0x9200002c=0x43fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x001e0005,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0xc0400000,0x92000024=0xc0000000,0x92000028=0x40000000,0x9200002c=0xc3fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x0003ffff,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x44fa0000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=16 PPC_POKE=0x92000008=0x00030004,0x9200000c=0x00020003,0x92000018=0x3f000000,0x9200001c=0x3f000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0xc9f42400
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=20 PPC_POKE=0x92000008=0x00010003,0x9200000c=0x00000002,0x92000018=0x00000000,0x9200001c=0x00000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=20 PPC_POKE=0x92000008=0x00010003,0x9200000c=0x00000000,0x92000018=0x00000000,0x9200001c=0x00000000,0x92000020=0x00000000,0x92000024=0x00000000,0x92000028=0x00000000,0x9200002c=0x00000000
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern const F32 lbl_80384888[];
extern const F32 lbl_8038488C[];
extern const F32 lbl_80384890[];
extern const F32 lbl_80384894[];
extern const F32 lbl_80384898[];
void fn_802B742C(void*, int);
}
struct O {
    char pad[8];
    U16 t;
    S16 s;
    U16 i;
    U16 fl;
    char pad2[0x18 - 0x10];
    F32 a, b, c;
    F32 da, db, dc;
};
extern "C" void fn_802B724C(O* o, int dt)
{
    if (o->fl & 2) {
        short s = o->s;
        unsigned short i = o->i;
        if (s != -1) {
            unsigned short t = o->t - dt;
            o->t = t;
            if ((short)t <= 0) {
                int tt = t;
                do {
                    tt = tt + s;
                    i = i + 1;
                } while ((short)tt <= 0);
                o->t = tt;
            }
        }
        fn_802B742C(o, i);
        if (o->fl & 1) {
            float f = (float)dt * lbl_80384888[0];
            float x = o->da * f + o->a;
            o->a = x;
            if (x > lbl_8038488C[0])
                o->a = x - lbl_8038488C[0];
            else if (x < lbl_80384890[0])
                o->a = x + lbl_8038488C[0];
            float y = o->db * f + o->b;
            o->b = y;
            if (y > lbl_8038488C[0])
                o->b = y - lbl_8038488C[0];
            else if (y < lbl_80384890[0])
                o->b = y + lbl_8038488C[0];
            float z = o->dc * f + o->c;
            if (z > lbl_80384894[0] || !(z >= lbl_80384898[0]))
                z = lbl_80384890[0];
            while (z < -lbl_80406F68)
                z += lbl_80406F6C;
            while (z > lbl_80406F68)
                z -= lbl_80406F6C;
            o->c = z;
        }
    }
}
