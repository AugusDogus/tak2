#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a2=0
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Box { Vec3f lo; Vec3f hi; };
extern "C" {
extern char lbl_803D6A08[];
extern GP(char) lbl_803D6A18;
extern U32 lbl_803C5D1C[];
extern const F32 lbl_80383E0C[], lbl_80383E10[];
char* fn_8029ABE0(void*);
int fn_8029ADF4(void*, void*);
char* fn_80275B34(void*, int);
int fn_80190C20(const char*, const char*);
int fn_8026FD28(void*, void*, Box*);  // out a3=6
char* fn_8029BA24(void);
void fn_80281F80(void*, void*);
}
extern "C" int fn_8029AEA0(char* o, char* node, const char* name)
{
    char* G = lbl_803D6A08;
    if (F(int, G, 0x30) == 0)
        return 0;
    if (!node) {
        for (char* p = F(char*, G, 0x10); p; p = F(char*, p, 0)) {
            char* q = F(char*, p, 0x2d0);
            if (q)
                F(unsigned, q, 0x14) = F(unsigned, q, 0x14) & ~0x10000000u;
        }
        int r = 1;
        for (char* p = lbl_803D6A18; p; p = F(char*, p, 0)) {
            char* q = F(char*, p, 0x2d0);
            if (q && !(F(unsigned, q, 0x14) & 0x10000000)) {
                if (!fn_8029AEA0(o, F(char*, p, 4), name))
                    r = 0;
                F(unsigned, F(char*, p, 0x2d0), 0x14) = F(unsigned, F(char*, p, 0x2d0), 0x14) | 0x10000000;
            }
        }
        return r;
    }
    char* a = fn_8029ABE0(node);
    if (!a)
        return 0;
    if (F(int, a, 0x328) != 0)
        return 1;
    if (F(int, a, 0x2d0) == 0)
        return 0;
    if (fn_8029ADF4(o, node) != 0)
        return 1;
    int idx = -1;
    char* sel = F(char*, a, 0x2d0);
    if (F(int, a, 0x2d4) != 0 && F(int, G, 0x34) != 0) {
        char* cand = 0;
        if (name) {
            for (int k = 0; k < F(int, a, 0x2d8); k++) {
                char* x = fn_80275B34(F(char*, a, 0x2d4), k);
                if (fn_80190C20(name, x + 0x18) != 0)
                    continue;
                cand = F(char*, x, 0x88);
                idx = k;
                break;
            }
        } else {
            float bestA = lbl_80383E0C[0];
            float bestV = lbl_80383E10[0];
            for (int k = 0; k < F(int, a, 0x2d8); k++) {
                char* x = fn_80275B34(F(char*, a, 0x2d4), k);
                Box v;
                if (!fn_8026FD28(x, o + 0x60, &v))
                    continue;
                Vec3f e(v.hi.x - v.lo.x, v.hi.y - v.lo.y, v.hi.z - v.lo.z);
                float area = e.x * e.y * e.z;
                if (area < bestA)
                    continue;
                Vec3f e2(F(float, x, 0xc) - F(float, x, 0), F(float, x, 0x10) - F(float, x, 4), F(float, x, 0x14) - F(float, x, 8));
                Vec3f ee = e2;
                float vol2 = ee.x * ee.y * ee.z;
                int take = 0;
                if (area > bestA)
                    take = 1;
                else if (area == bestA)
                    take = vol2 > bestV;
                if (take) {
                    cand = F(char*, x, 0x88);
                    bestA = area;
                    bestV = vol2;
                    idx = k;
                }
            }
        }
        if (cand)
            sel = cand;
    }
    char* n = fn_8029BA24();
    if (!n)
        return 0;
    F(unsigned, n, 0x14) = F(unsigned, n, 0x14) & ~3u;
    F(char*, n, 0) = o;
    fn_80281F80(sel, n);
    char* p7 = F(char*, F(char*, o, 0x94), 0x18);
    if (p7) {
        if ((F(unsigned, p7, 0) & lbl_803C5D1C[1]) == lbl_803C5D1C[0])
            F(int, p7, 0x408) = idx;
    }
    if (F(unsigned short, o, 2) & 0x200) {
        for (char* q = n; q; q = F(char*, q, 0xc))
            F(unsigned, q, 0x14) = F(unsigned, q, 0x14) | 0x20000000;
    }
    return 1;
}
