#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
struct V3 { F32 x, y, z; };
struct M9 { F32 m[9]; };
struct S { S32 kind; V3 n; V3 d; F32 len; GP(M9) mat; GP(V3) vec; };
struct In { char pad[4]; V3 a; V3 b; M9 m; char pad2[0x60 - 0x40 + 0]; };
extern "C" void* __builtin_new(unsigned);
extern "C" {
extern S32 lbl_80405750;
extern const F32 lbl_80381E10[];
void fn_8021D270(void*, int); // out a1=3
void* fn_802C44FC(void*, void*, float, int);
int fn_8025F9D4(void*);
void fn_802654D0(void*, void*); // out a1=4
void* fn_802656C0(float, float, void*, int, S*, int, void*);
void fn_802C4864(void*, void*);
float fn_8018CF54(float);
}
struct O { char pad[0xb0]; GP(void) g; S32 cnt; };
extern "C" void* fn_80266878(O* o, char* m)
{
    if (o->g == 0) {
        void* p = __builtin_new(0x40);
        char t[0x20];
        fn_8021D270(t, lbl_80405750);
        o->g = fn_802C44FC(p, t, lbl_80381E10[0], 0x20);
        if (o->g == 0)
            return 0;
    }
    int a = fn_8025F9D4(m + 0x40);
    char buf[0x20];
    float f = *(F32*)(m + 0x60);
    fn_802654D0(buf, m);
    S s;
    M9 mat;
    V3 vec;
    V3 n;
    V3 d2;
    V3 dd;
    s.kind = 2;
    s.mat = &mat;
    s.vec = &vec;
    n.y = -*(F32*)(m + 8);
    n.z = -*(F32*)(m + 0xc);
    n.x = -*(F32*)(m + 4);
    s.n = n;
    s.d = *(V3*)(m + 4);
    d2 = *(V3*)(m + 4);
    float len = fn_8018CF54(s.d.x * s.d.x + s.d.y * s.d.y + s.d.z * s.d.z);
    s.len = len;
    mat = *(M9*)(m + 0x1c);
    vec = *(V3*)(m + 0x10);
    void* mem = __builtin_new(0xb0);
    int c = o->cnt;
    o->cnt = c + 1;
    void* r = fn_802656C0(f, *(F32*)(m + 0x98), mem, c, &s, a, buf);
    if (r) {
        fn_802C4864(o->g, r);
        return r;
    }
    return 0;
}
