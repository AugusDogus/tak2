#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
char* fn_802AB73C(void*, void*, S32*);
int fn_8023B958(void* actor, const char* name, unsigned char* node);
void fn_8023BB9C(void* actor, int node, Mtx33* m);
}

static inline void Mul(Mtx33& r, const Mtx33& a, const Mtx33& b) {
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[3] + a.m[2] * b.m[6];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[4] + a.m[2] * b.m[7];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[5] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[3] + a.m[5] * b.m[6];
    r.m[4] = a.m[3] * b.m[1] + a.m[4] * b.m[4] + a.m[5] * b.m[7];
    r.m[5] = a.m[3] * b.m[2] + a.m[4] * b.m[5] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[3] + a.m[8] * b.m[6];
    r.m[7] = a.m[6] * b.m[1] + a.m[7] * b.m[4] + a.m[8] * b.m[7];
    r.m[8] = a.m[6] * b.m[2] + a.m[7] * b.m[5] + a.m[8] * b.m[8];
}

static inline void SetDir(char* o, Vec3f d) { F(Vec3f, o, 0x5fa4) = d; }

// Script (object, node name): aim direction (+0x5fa4) = forward axis of the node matrix times
// the object's rotation.
extern "C" void fn_80018E40(char* a, void* b) {
    Mtx33 m;
    Vec3f f;
    unsigned char node;
    int own;
    char* o = fn_801D5FBC(a, b, 0);
    char* name = fn_802AB73C(a, b, &own);
    fn_8023B958(o, name, &node);
    fn_8023BB9C(o, node, &m);
    Mtx33 n;
    {
        Mtx33 t;
        Mul(t, m, F(Mtx33, o, 0x40));
        n = t;
    }
    f = Vec3f(n.m[6], n.m[7], n.m[8]);
    SetDir(o, f);
    if (own && name) delete[] name;
}
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=0 PPC_RET=fn_802AB73C=0x92600000
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0
// ppcdiff-run: PPC_AFTER=fn_802AB73C:a3+0=1 PPC_RET=fn_802AB73C=0x92600000 PPC_SEEDSTUB=1
