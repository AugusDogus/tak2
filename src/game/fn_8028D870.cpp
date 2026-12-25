#include "port/types.h"
#include "math/vec.h"
struct Node {
    GP(Node) next; S32 a; S32 b;
    Vec3f pos; GP(Vec3f) ppos;
    Vec3f dir; GP(Vec3f) pdir;
    F32 val; GP(F32) pval;
    Vec3f vel; GP(Vec3f) pvel;
    F32 f44; F32 f48; S32 i4c; F32 f50; F32 f54; S32 i58; S32 i5c; S32 i60; S32 i64; S32 i68; S32 i6c;
};
struct Mgr {
    char pad[0x450]; char pool[0xdc]; S32 on; char pad530[0x5c]; S32 s1; S32 s2;
};
extern "C" {
extern Mgr gParticleSystem;
extern char lbl_803D6710[];
Node* fn_801BBBB8(void*);
void ParticleMgr__FlushSpawnRequests(void);
void SList__PushFront(void*, void*);
float fn_8029243C(float, void*);
}
// skip a12 a13 a14 a15
extern "C" void fn_8028D870(int a, int b, Vec3f* p, Vec3f* q, F32* r, Vec3f* s, float f1, float f2, float f3, void* obj, int c, float f4, int st1, int st2, int st3, int st4)
{
    int old1 = gParticleSystem.s1;
    int old2 = gParticleSystem.s2;
    gParticleSystem.s1 = 0;
    gParticleSystem.s2 = 0;
    if (!gParticleSystem.on || f2 == 0.0f || f3 == 0.0f) return;
    Node* n = fn_801BBBB8(gParticleSystem.pool);
    if (!n) {
        ParticleMgr__FlushSpawnRequests();
        n = fn_801BBBB8(gParticleSystem.pool);
    }
    n->i4c = st1;
    n->a = a;
    n->b = b;
    if (p) {
        n->pos = *p;
        n->ppos = &n->pos;
    } else
        n->ppos = 0;
    if (q) {
        n->dir = *q;
        n->pdir = &n->dir;
        if ((*q * *q).Ref().Sum() == 0.0f) n->pdir = 0;
    } else
        n->pdir = 0;
    if (r) {
        n->val = *r;
        n->pval = &n->val;
    } else
        n->pval = 0;
    if (s) {
        n->vel = *s;
        n->pvel = &n->vel;
    } else
        n->pvel = 0;
    n->f44 = f1;
    n->i58 = c;
    if (obj)
        n->f48 = fn_8029243C(f2, obj);
    else
        n->f48 = f2;
    n->f50 = f3;
    n->f54 = f4;
    n->i5c = old1;
    n->i60 = old2;
    n->i64 = st2;
    n->i68 = st4;
    n->i6c = st3;
    SList__PushFront(lbl_803D6710, n);
}
