#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=1
// ppcdiff-run: PPC_ARGS=a2=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
struct TypeId { U32 value, mask; };
struct GB { VS8(a) VS4(b) virtual int V12(); virtual void V13(int); };
struct G : GB { S32 x4; S32 e8; S32 pad; S32 h10, h14, h18; S32 slots[64]; };
struct M { U32 type; char pad[0x2c]; VS8(a) VS8(b) VS8(c) VS5(d) virtual int V29(void*); };
struct P { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS6(f) virtual void V46(Vec3f* v); virtual void V47(); };
extern "C" {
extern TypeId lbl_803C5CFC[]; extern TypeId lbl_803C5C6C[];
extern S32 lbl_8040706C, lbl_80407070, lbl_80407084, lbl_80407088;
extern GP(G) lbl_80405774;
int fn_802C1648(void*, Vec3f*, Vec3f*);
void fn_802C217C(void*, Vec3f*, Vec3f*, F32*, F32*);
void fn_801B30B4(void*, void*, Vec3f*, Vec3f*);
}
static inline void Push(G* g, int id) {
    int a = g->h10;
    if (a > 0x7ffffffe) { a = 0; g->h18 = 0; } else a = a + 1;
    g->h10 = a;
    int b = g->h14;
    if (b > 0x7ffffffe) { g->h14 = 0; g->h18 = 1; } else g->h14 = b + 1;
    g->e8 = g->h10;
    if (id >= 0) g->slots[g->h10 & 63] = id; else g->slots[g->h10 & 63] = g->x4;
    g->V13(g->V12());
}
extern "C" int fn_801B10B8(P* a, M* m, char* b) {
    unsigned t = m->type;
    G* g;
    void* other;
    if ((t & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        int fl = m->V29(a);
        if (fl & lbl_8040706C) return lbl_80407084;
        if (!(fl & lbl_80407070)) return lbl_80407084;
        other = F(void*, m, 0x98);
    } else {
        g = lbl_80405774;
        other = g;
        char* d = F(char*, F(char*, b, 0x1c), 0x1c);
        int kind = F(int, d, 0x14);
        if (kind == 2) {
            char* list = F(char*, d, 0x34);
            char* first = (list && F(int, list, 0x18) > 0) ? F(GP(char)*, list, 0x20)[0] : 0;
            if (first) Push(g, F(unsigned char, first, 0x6));
        } else if (kind == 3) {
            if ((t & lbl_803C5C6C[0].mask) == lbl_803C5C6C[0].value)
                Push(g, F(unsigned char, F(char*, d, 0x1c), 0x5a));
        }
    }
    Vec3f v0;
    Vec3f v1;
    if (!fn_802C1648(b, &v0, &v1)) return lbl_80407084;
    float s;
    float u;
    fn_802C217C(b, &v0, &v1, &s, &u);
    s = s + u;
    if (a == F(P*, b, 0x18)) v1 = Vec3f(-v1.x, -v1.y, -v1.z);
    Vec3f w = v1 * s;
    a->V46(&w);
    a->V47();
    fn_801B30B4((char*)a + 0x190, other, &v0, &v1);
    return lbl_80407088;
}
