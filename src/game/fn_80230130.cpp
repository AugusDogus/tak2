#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void fn_8022BB40(void*);
int fn_80236DB8(void*);
}
static inline Vec3f* Push(char* L)
{
    int cnt = F(int, L, 0x18);
    int cap = F(int, L, 0x1c);
    int need = cnt + 1;
    int extra = need - cap;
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
            Vec3f* nd = new Vec3f[ncap];
            int done = 0;
            if (nd) {
                for (int i = 0; i < F(int, L, 0x1c); i++)
                    nd[i] = ((Vec3f*)F(char*, L, 0x20))[i];
                if (F(char*, L, 0x20))
                    delete[] F(Vec3f*, L, 0x20);
                F(Vec3f*, L, 0x20) = nd;
                done = 1;
                F(int, L, 0x1c) = ncap;
            }
            ok = done != 0;
        } else {
            int cur = F(int, ar, 0xc);
            int end = cur + extra * 0xc;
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
    if (!ok)
        return 0;
    int c = F(int, L, 0x18);
    Vec3f* d = F(Vec3f*, L, 0x20);
    F(int, L, 0x18) = c + 1;
    return d + c;
}
extern "C" void fn_80230130(char* o)
{
    F(unsigned, o, 0x20) = F(unsigned, o, 0x20) | 0x10;
    if (!(F(unsigned, o, 0x20) & 1))
        fn_8022BB40(o);
    if (F(int, o, 0xac) == 0)
        return;
    char* s = o + 0x28;
    if (!fn_80236DB8(s))
        return;
    int n = 0;
    if (F(char*, s, 0x10))
        n = F(int, F(char*, s, 0x10), 0x18);
    for (int i = 0; i < n; i++) {
        char* L = F(char*, s, 0x10);
        Vec3f p = F(Vec3f, F(char*, L, 0x20), i * 0x18);
        char* box = F(char*, o, 0x18);
        Vec3f* org = F(Vec3f*, box, 0x24);
        Vec3f d(p.x - org->x, p.y - org->y, p.z - org->z);
        F32* m = F(F32*, box, 0x20);
        Vec3f q(d.x * m[0] + d.y * m[1] + d.z * m[2],
                d.x * m[3] + d.y * m[4] + d.z * m[5],
                d.x * m[6] + d.y * m[7] + d.z * m[8]);
        int in = 0;
        F32* mn = (F32*)(box + 4);
        F32* mx = (F32*)(box + 0x10);
        if (!(q.x < mn[0]))
            if (!(q.x > mx[0]))
                if (!(q.y < mn[1]))
                    if (!(q.y > mx[1]))
                        if (!(q.z < mn[2]))
                            in = q.z <= mx[2];
        if (in) {
            Vec3f* slot = Push(F(char*, o, 0xac));
            if (!slot)
                return;
            *slot = p;
        }
    }
}
