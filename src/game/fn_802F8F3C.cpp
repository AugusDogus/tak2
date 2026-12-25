#include "port/types.h"
#include "math/vec.h"
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern S32 lbl_80406104;
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
void fn_802B7A88(int, int, float);
void fn_802B7B4C(void);
}
struct Nd {
    F32 vx, vy, vz; char pad[0x14 - 0xc]; F32 f14, f18, f1c, f20, f24, f28; S32 f2c, f30, f34, f38;
    Nd(int p1, int p2, int p3, float a, float b, float c, float t, float x, float y, float z) {
        f1c = a;
        f20 = b;
        f24 = c;
        f28 = 1.0f / t;
        f2c = p1;
        f30 = p3;
        f34 = p2;
        vx = x;
        vy = y;
        vz = z;
        if (x == 0.0f && y == 0.0f && z == 0.0f) f38 = 1;
        else f38 = 0;
        f18 = 1.0f;
        f14 = 0.0f;
    }
};
struct PList {
    GP(GP(Nd)) data;
    S32 count, cap, grow, clearOnFree;
    void Insert(int i, Nd* const& v)
    {
        if (count == cap) {
            int oldSize = count * 4 /* guest pointer size */;
            int newSize = (count + grow) * 4 /* guest pointer size */;
            GP(Nd)* nd = (GP(Nd)*)new char[newSize];
            if (!nd)
                return;
            if (data) {
                memcpy(nd, data, oldSize);
                if (data)
                    delete data;
            }
            data = nd;
            cap = cap + grow;
            if (clearOnFree)
                memset((char*)nd + oldSize, 0, newSize - oldSize);
        }
        GP(Nd)* d = data;
        GP(Nd)* at = d + i;
        int tail = count - i;
        if (tail)
            memmove(at + 1, at, tail * 4 /* guest pointer size */);
        d[i] = v;
        count++;
    }
    void Add(Nd* const& v) { Insert(count, v); }
};
struct ListOwner { GP(PList) l; S32 owns; void Add(Nd* n) { l->Add(n); } };
extern "C" ListOwner lbl_803E748C[][2];
extern "C" Nd* fn_802F8F3C(int a, float f28, int p1, float f29, int p2, float f30, float f31, int kind, float f27, float f26, float f25, int p3)
{
    Nd* n = new Nd(p1, p2, p3, f28, f29, f30, f31, f27, f26, f25);
    lbl_803E748C[kind][a].Add(n);
    if (kind == 0)
        fn_802B7A88(1, lbl_80406104, 1.0f);
    else
        fn_802B7B4C();
    return n;
}
