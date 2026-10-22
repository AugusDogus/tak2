#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern const F32 lbl_8038A6B8[];
extern const F32 lbl_8038A6BC[];
extern char lbl_803E748C[];
extern S32 lbl_80406104;
void* memset(void*, int, unsigned int);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned int);
void fn_802B7A88(int, int, float);
void fn_802B7B4C(void);
}
extern "C" void* __builtin_new(unsigned);
struct Nd {
    F32 v0, v1, v2; char pad[0x14 - 0xc]; F32 f14, f18, f1c, f20, f24, f28; S32 f2c, f30, f34, f38;
};
struct PList {
    GP(GP(Nd)) data;
    S32 count, cap, grow, clearOnFree;
    void Add(Nd* const& v)
    {
        int i = count;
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
};
extern "C" Nd* fn_802F8F3C(int a, int p1, int p2, int kind, int p3, float f28, float f29, float f30, float f31, float f27, float f26, float f25)
{
    Nd* n = (Nd*)__builtin_new(0x3c);
    float k = lbl_8038A6B8[0] / f31;
    n->f1c = f28;
    n->f20 = f29;
    n->f24 = f30;
    n->f2c = p1;
    n->f30 = p3;
    n->f34 = p2;
    n->v0 = f27;
    n->v1 = f26;
    n->v2 = f25;
    n->f28 = k;
    int z = 0;
    if (f27 == lbl_8038A6BC[0] && f26 == lbl_8038A6BC[0] && f25 == lbl_8038A6BC[0])
        z = 1;
    n->f38 = z;
    n->f18 = lbl_8038A6B8[0];
    n->f14 = lbl_8038A6BC[0];
    PList* l = *(GP(PList)*)(lbl_803E748C + (a * 8 + kind * 16));
    Nd* t = n;
    l->Add(t);
    if (kind == 0)
        fn_802B7A88(1, lbl_80406104, lbl_8038A6B8[0]);
    else
        fn_802B7B4C();
    return n;
}
