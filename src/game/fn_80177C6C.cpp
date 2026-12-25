#include "port/types.h"
struct Seg { char d[0x24]; GP(Seg) next; };
struct Trail {
    S32 a, b;
    F32 x, y, z;
    F32 px, py, pz;
    S32 owner, n24;
    F32 scale;
    S32 n2c, n30, n34;
    char d38[0x24];
    S32 on;
    char d60[0x104];
    GP(Seg) segs;
    F32 t168, t16c, t170;
};
extern "C" void fn_801788B0(Trail*, int);
extern "C" void fn_8017854C(Trail*, int, float);
extern "C" void fn_8020F138(char*);
extern "C" void fn_80177C6C(Trail* p, int a) {
    if (p->segs) {
        Seg* n = p->segs;
        while (n) {
            Seg* next = n->next;
            delete n;
            n = next;
        }
        p->segs = 0;
    }
    fn_801788B0(p, a);
    p->px = 0.0f;
    p->py = 0.0f;
    p->pz = 0.0f;
    p->scale = 1.0f;
    p->a = 0;
    p->b = 0;
    if (p->on) fn_8017854C(p, a, 0.0f);
    fn_8020F138(p->d38);
    p->t168 = 0.0f;
    p->t16c = 0.0f;
    p->t170 = 0.0f;
}
