#include "port/types.h"
extern "C" void* __builtin_new(unsigned);
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct Req { V3 a; V3 b; V3 c; V3 d; S32 f30; S32 f34; F32 f38; char pad[4]; F32 f40; };
struct O { char pad[0x34]; V3 p; char pad2[0x4d8 - 0x40]; GP(Req) r; };
extern "C" {
extern const float lbl_8037CAFC[];
extern const float lbl_8037CB00[];
float fn_8018CF54(float);
void fn_801E2870(O*, int);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x0,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x41200000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_RET=fn_801BB8D8=0x92600000 PPC_POKE=0x920004d8=0x0,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f800000,0x92000038=0x40000000,0x9200003c=0x40400000
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0x92100000,a3=0x92200000,a4=0x92300000,f1=0.5 PPC_POKE=0x920004d8=0x92500000,0x92100000=0x3f800000,0x92100004=0x40000000,0x92100008=0x40400000,0x92000034=0x3f80a3d7,0x92000038=0x40000000,0x9200003c=0x40400000
extern "C" void fn_801E26B4(O* o, V3* t, V3* b, V3* c, float f)
{
    if (o->r == 0)
        o->r = (Req*)__builtin_new(0x44);
    V3* p = &o->p;
    V3 d(p->x - t->x, p->y - t->y, p->z - t->z);
    V3 sq(d.x * d.x, d.y * d.y, d.z * d.z);
    float len = fn_8018CF54(sq.x + sq.y + sq.z);
    if (len < lbl_8037CAFC[0]) {
        o->p = *t;
        fn_801E2870(o, 0);
    } else {
        o->r->f34 = 1;
        o->r->f30 = 7;
        o->r->a = o->p;
        o->r->b = *t;
        o->r->f38 = lbl_8037CB00[0];
        o->r->f40 = f;
        o->r->c = *b;
        o->r->d = *c;
        fn_801E2870(o, 1);
    }
}
