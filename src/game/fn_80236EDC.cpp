#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_ARGS=a1=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Ent { Vec3f pos; Vec3f val; };
extern "C" {
extern const F32 lbl_8037FB64[];
}
extern "C" int fn_80236EDC(char* o, Vec3f* p, Vec3f* q)
{
    char* L = F(char*, o, 0x10);
    int n = F(int, L, 0x18);
    for (int i = 0; i < n; i++) {
        Ent* e = (Ent*)(F(char*, L, 0x20) + i * 0x18);
        Vec3f d(p->x - e->pos.x, p->y - e->pos.y, p->z - e->pos.z);
        Vec3f sq(d.x * d.x, d.y * d.y, d.z * d.z);
        if (sq.x + sq.y + sq.z < lbl_8037FB64[0])
            return i;
    }
    L = F(char*, o, 0x10);
    int cnt = F(int, L, 0x18);
    int cap = F(int, L, 0x1c);
    int extra = cnt + 1 - cap;
    int ok = 1;
    if (extra > 0) {
        char* ar = F(char*, L, 0);
        if (!ar) {
            int step = F(int, L, 0x14);
            int add = step;
            if (step < extra) {
                do add += step; while (add < extra);
            }
            int ncap = cap + add;
            Ent* nd = new Ent[ncap];
            int done = 0;
            if (nd) {
                for (int i = 0; i < F(int, L, 0x1c); i++)
                    nd[i] = ((Ent*)F(char*, L, 0x20))[i];
                if (F(char*, L, 0x20))
                    delete[] F(Ent*, L, 0x20);
                F(Ent*, L, 0x20) = nd;
                done = 1;
                F(int, L, 0x1c) = ncap;
            }
            ok = done != 0;
        } else {
            int cur = F(int, ar, 0xc);
            int end = cur + extra * 0x18;
            int got;
            if ((unsigned)end < F(unsigned, ar, 0x14)) {
                F(int, ar, 0xc) = end;
                F(int, L, 8) = end;
                F(int, L, 0xc) = F(int, ar, 0xc);
                got = F(int, ar, 0) + cur;
            } else
                got = 0;
            if (got == 0)
                ok = 0;
            else {
                F(int, L, 0x1c) = F(int, L, 0x1c) + extra;
                ok = 1;
            }
        }
    }
    Ent* slot;
    if (!ok)
        slot = 0;
    else {
        int c = F(int, L, 0x18);
        Ent* d = F(Ent*, L, 0x20);
        F(int, L, 0x18) = c + 1;
        slot = d + c;
    }
    if (!slot)
        return -1;
    slot->pos = *p;
    slot->val = *q;
    return n;
}
