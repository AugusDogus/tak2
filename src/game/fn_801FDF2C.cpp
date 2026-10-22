#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_8026BB24=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Cv { char pad[0x14]; VS1(a) virtual V3 S1(float); virtual V3 S2(float); };
struct O {
    char pad[4]; GP(Cv) c; char pad2[0x1c - 8]; F32 t; char pad3[0x24 - 0x20]; F32 f24; F32 f28; F32 f2c; char pad4[0x38 - 0x30];
    V3 p38; V3 p44; char pad5[0x7c - 0x50]; S32 f7c; char pad6[0x84 - 0x80]; S32 f84; char pad7[0x8c - 0x88]; S32 f8c;
};
extern "C" {
extern const F32 lbl_8037D0D4[];
float fn_8026BB1C(Cv*);
int fn_8026BB24(Cv*);
void fn_801FE910(O*);
V3 fn_8026CE50(Cv*, float);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)
V3 fn_8026CF70(Cv*, float);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)
}
extern "C" void fn_801FDF2C(O* o, float dt)
{
    float z = lbl_8037D0D4[0];
    float t = o->t + dt;
    o->f7c = 0;
    o->t = t;
    if (t < z || !(o->t <= fn_8026BB1C(o->c))) {
        o->f7c = 1;
        if (fn_8026BB24(o->c)) {
            fn_801FE910(o);
        } else if (o->f84) {
            float a = -o->f2c;
            float b = -o->f24;
            o->f2c = a;
            o->f28 = b;
        } else {
            if (!(o->t >= z))
                o->t = z;
            else
                o->t = fn_8026BB1C(o->c);
            o->f2c = lbl_8037D0D4[0];
        }
    }
    V3 r;
    V3* p = &r;
    if (o->f8c) {
        *(V3*)(p) = fn_8026CE50(o->c, o->t);
        o->p44 = *p;
        *(V3*)(p) = fn_8026CF70(o->c, o->t);
    } else {
        *p = o->c->S1(o->t);
        o->p44 = *p;
        *p = o->c->S2(o->t);
    }
    o->p38 = *p;
}
