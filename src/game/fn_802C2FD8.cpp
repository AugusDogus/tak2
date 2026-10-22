#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
struct VC { VS8(a) VS3(b) virtual int Q(void* pos, int a5, int k); };
extern "C" {
extern TypeId lbl_803C5CFC[];
extern TypeId lbl_803C5C6C[];
extern TypeId lbl_803C5C5C[];
int fn_80237668(void*, int, void*);
void fn_802377A8(void*, void*, int);
}
static inline float Dist2(const Vec3f& a, const F32* b)
{
    Vec3f d(a.x - b[0], a.y - b[1], a.z - b[2]);
    Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
    return sq.x + sq.y + sq.z;
}
extern "C" void fn_802C2FD8(char* node, Vec3f* pos, int a5, unsigned char* outA, unsigned char* outB)
{
    *outA = 0xff;
    *outB = 0xff;
    if (!node)
        return;
    char* X = F(char*, node, 0x14);
    if ((F(unsigned, X, 0) & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        VC* c = F(VC*, X, 0x98);
        if (c)
            *outA = c->Q(pos, a5, -1);
    }
    char* Y = F(char*, node, 0x18);
    if ((F(unsigned, Y, 0) & lbl_803C5C6C[0].mask) == lbl_803C5C6C[0].value) {
        char* nd = F(char*, node, 0x1c);
        if (!nd)
            return;
        char* e = F(char*, nd, 0x18);
        float best = Dist2(*pos, F(F32*, e, 0x24));
        *outB = F(unsigned char, e, 0x5a);
        for (char* n = F(char*, nd, 0x28); n; n = F(char*, n, 0x28)) {
            char* e2 = F(char*, n, 0x18);
            float dd = Dist2(*pos, F(F32*, e2, 0x24));
            if (dd < best) {
                best = dd;
                *outB = F(unsigned char, e2, 0x5a);
            }
        }
    } else if ((F(unsigned, Y, 0) & lbl_803C5C5C[0].mask) == lbl_803C5C5C[0].value) {
        char* s = F(char*, node, 0x1c);
        char* m = F(char*, s, 0x1c);
        char* mm = 0;
        if (F(int, m, 0x14) == 2)
            mm = m + 0x28;
        if (!mm)
            return;
        float pt[3];
        if (!fn_80237668(mm, 0, pt))
            return;
        float best = Dist2(*pos, pt);
        int idx = 0;
        char* lst = F(char*, mm, 0xc);
        int n = 0;
        if (lst)
            n = F(int, lst, 0x18);
        for (int k = 1; k < n; k++) {
            float tmp[3];
            fn_802377A8(tmp, mm, k);
            float dd = Dist2(*pos, tmp);
            if (dd < best) {
                best = dd;
                idx = k;
            }
        }
        char* l2 = F(char*, mm, 0xc);
        char* ent = F(char*, F(char*, l2, 0x20), idx * 0x4c);
        *outB = F(unsigned char, ent, 6);
    } else if ((F(unsigned, Y, 0) & lbl_803C5CFC[0].mask) == lbl_803C5CFC[0].value) {
        VC* c = F(VC*, Y, 0x98);
        if (c)
            *outB = c->Q(pos, a5, -1);
    }
}
