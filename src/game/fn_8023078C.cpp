#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037F878[];
extern const F32 lbl_8037F87C[];
extern const F32 lbl_8037F880[];
extern const F32 lbl_8037F884[];
}
// Reserve `need` more int slots in the array object p (heap, or its arena when p->0 is set).
static inline int Reserve(char* p, int need)
{
    int cap = F(int, p, 0x1c);
    char* a2 = F(char*, p, 0);
    int ok;
    if (!a2) {
        int step = F(int, p, 0x14);
        int ncap = step;
        if (ncap < need) {
            do {
                ncap += step;
            } while (ncap < need);
        }
        int total = cap + ncap;
        S32* nd = (S32*)operator new[](total * 4);
        ok = 0;
        if (nd) {
            for (int i = 0; i < F(int, p, 0x1c); i++)
                nd[i] = F(S32*, p, 0x20)[i];
            if (F(char*, p, 0x20))
                operator delete[](F(char*, p, 0x20));
            F(S32*, p, 0x20) = nd;
            F(int, p, 0x1c) = total;
            ok = 1;
        }
    } else {
        int pos = F(int, a2, 0xc);
        int sz = need * 4;
        char* mem = 0;
        if ((unsigned)(pos + sz) < F(unsigned, a2, 0x14)) {
            F(int, a2, 0xc) = pos + sz;
            F(int, p, 8) = pos + sz;
            F(int, p, 0xc) = F(int, a2, 0xc);
            mem = F(char*, a2, 0) + pos;
        }
        if (!mem)
            ok = 0;
        else {
            F(int, p, 0x1c) = F(int, p, 0x1c) + need;
            ok = 1;
        }
    }
    return ok;
}
extern "C" void fn_8023078C(char* node, char* arr, F32* org, F32* dir)
{
    float tmin, tmax;
    int ok;
    float one = lbl_8037F878[0];
    if (IsZero(dir[0], one)) {
        if (org[0] < F(float, node, 0) || org[0] > F(float, node, 8))
            return;
        tmin = lbl_8037F87C[0];
        tmax = lbl_8037F880[0];
    } else {
        float inv = one / dir[0];
        float a, b;
        if (inv >= lbl_8037F884[0]) {
            a = F(float, node, 0) - org[0];
            b = F(float, node, 8) - org[0];
        } else {
            a = F(float, node, 8) - org[0];
            b = F(float, node, 0) - org[0];
        }
        tmin = a * inv;
        tmax = b * inv;
    }
    if (IsZero(dir[2], one)) {
        ok = 0;
        if (!(org[2] < F(float, node, 4)))
            ok = !(org[2] > F(float, node, 0xc));
    } else {
        float inv = one / dir[2];
        float a, b;
        if (inv >= lbl_8037F884[0]) {
            a = F(float, node, 4) - org[2];
            b = F(float, node, 0xc) - org[2];
        } else {
            a = F(float, node, 0xc) - org[2];
            b = F(float, node, 4) - org[2];
        }
        float far = b * inv;
        float near = a * inv;
        if (near > tmax || !(far >= tmin))
            return;
        if (near > tmin)
            tmin = near;
        if (far < tmax)
            tmax = far;
        ok = 1;
    }
    if (!ok)
        return;
    if (tmin > lbl_8037F878[0])
        return;
    if (tmax < lbl_8037F884[0])
        return;
    unsigned n = F(unsigned, node, 0x24);
    if (n) {
        int total = F(int, arr, 0x18) + n;
        int need = total - F(int, arr, 0x1c);
        int good = 1;
        if (need > 0)
            good = Reserve(arr, need);
        S32* dst = 0;
        if (good) {
            int c = F(int, arr, 0x18);
            F(int, arr, 0x18) = c + n;
            dst = F(S32*, arr, 0x20) + c;
        }
        if (!dst)
            return;
        for (unsigned i = 0; i < F(unsigned, node, 0x24); i++) {
            *dst = F(int, node, 0x20) + i * 0x5c;
            dst++;
        }
    }
    if (F(char*, node, 0x10))
        fn_8023078C(F(char*, node, 0x10), arr, org, dir);
    if (F(char*, node, 0x14))
        fn_8023078C(F(char*, node, 0x14), arr, org, dir);
    if (F(char*, node, 0x18))
        fn_8023078C(F(char*, node, 0x18), arr, org, dir);
    if (F(char*, node, 0x1c))
        fn_8023078C(F(char*, node, 0x1c), arr, org, dir);
}
