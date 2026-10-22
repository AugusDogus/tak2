#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_8023B958=0
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_80380500[]; extern char lbl_803804C8[];
int fn_8023B958(void* a, int b, void* c);
struct Ret3 { F32 x, y, z; };   // 3-float result returned by value (the callee's definition)
Ret3 fn_8023BAB8(void* a, int c);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
int fn_801B77D8(const char* f, ...);
}
struct V { F32 x, y, z; };
struct Sub { S32 d[4]; };
struct O { GP(void) p0; char pad[8]; VS3(f0) virtual void s3(int a, void* v); };
extern "C" void fn_8023DAEC(O* o, int a, int b) {
    V v;
    float z = lbl_80380500[0];
    unsigned char buf[8];
    v.x = z;
    v.z = z;
    v.y = z;
    if (fn_8023B958(o->p0, b, buf)) {
        V t;
        *(Ret3*)&t = fn_8023BAB8(o->p0, buf[0]);
        v.x = t.x;   // all three components (the original reloads 0x20(r1) into v.x)
        v.z = t.z;
        v.y = t.y;
    } else {
        fn_801B77D8(lbl_803804C8, b);
    }
    o->s3(a, &v);
}
