#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
#include "game/vtab.h"
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct Own { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int Q54(); };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_803C5CAC[];
extern const F32 lbl_8037D0BC[];
extern const F32 lbl_8037D0C0[];
extern const F32 lbl_8037D0C4[];
extern F32 lbl_80405900;
extern S32 lbl_80405BEC, lbl_803D6A94;
float fn_8026D5E8(int);
extern const F32 lbl_8037CBA8[];
extern const F32 lbl_8037CBAC[];
extern const F32 lbl_8037CBB0[];
extern const F32 lbl_8037CBB4[];
extern F32 lbl_80405908;
extern void fn_80204874(void*);
extern const F32 lbl_8037CBB8[];
extern void fn_80004020(void*, int);
extern S32 lbl_80406FC8, lbl_80405BBC, lbl_80405BC8, lbl_80405BF4, lbl_80406FC4;
extern S32 lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
extern char lbl_80344E68[], lbl_80384B20[], lbl_80344E50[];
void fn_8021D378(void*, void*, void*, void*);  // in a4=36

}
static inline void Release(char* n)
{
    if (n) {
        if (F(L*, n, 0)) {
            ((N*)n)->D(2);
            L* l = F(L*, n, 0);
            if (F(int, n, 0xc) == l->head) {
                l->tail = F(int, n, 4);
                int p = F(int, n, 4);
                if (p == -1)
                    l->head = 0;
                else {
                    char* t = l->base + p;
                    int h = F(int, t, 0xc);
                    l->head = h;
                    F(int, t, 8) = h;
                }
            } else {
                char* t = l->base + F(int, n, 8);
                F(int, t, 4) = F(int, n, 4);
                if (F(int, n, 4) != -1)
                    F(int, l->base + F(int, n, 4), 8) = F(int, n, 8);
            }
        } else
            ((N*)n)->D(3);
    }
}
extern "C" Vec3f fn_801FD67C(char* o)
{
    Vec3f res(lbl_8037D0BC[0], lbl_8037D0C0[0], lbl_8037D0BC[0]);
    if (F(int, o, 0x8c) == 0 && F(int, o, 0x90) != 0) {
        char* ow = F(char*, o, 0);
        if (F(int, o, 0x94) != 0 && ow && F(int, F(char*, F(char*, ow, 0x80), 0x94), 0xc) == lbl_803D6A94) {
            int R[48];
            float zero = lbl_8037D0BC[0];
            R[0] = lbl_803C5CAC[0]; R[1] = lbl_803C5CAC[1]; R[2] = lbl_803C5CAC[2]; R[3] = lbl_803C5CAC[3];
            R[4] = lbl_80405BBC | lbl_80405BC8;
            R[5] = lbl_80405BF4;
            R[6] = lbl_80405BBC; R[7] = lbl_80405BBC; R[8] = lbl_80405BBC;
            R[9] = 0; R[10] = 0;
            R[11] = (int)((char*)R + 0x5c);
            R[12] = (int)lbl_80384B20;
            R[13] = 1;
            R[14] = (int)lbl_80344E68;
            R[15] = (int)((char*)R + 0x5c);
            R[16] = 0; R[17] = 0; R[18] = 0; R[19] = 0; R[20] = 0; R[21] = 0;
            R[22] = -1;
            R[23] = 1;
            F(float, R, 0x60) = F(float, o, 0x44);
            F(float, R, 0x64) = F(float, o, 0x48) + lbl_8037D0C0[0];
            F(float, R, 0x68) = F(float, o, 0x4c);
            F(float, R, 0x6c) = zero;
            F(float, R, 0x70) = lbl_8037D0C4[0];
            F(float, R, 0x74) = zero;
            int m = ((lbl_80406FBC & lbl_80406FD4) & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
            m = m & ~lbl_80406FD8;
            m = m | (lbl_80406FC0 & lbl_80406FD8);
            m = (m & ~lbl_80406FD4) | (lbl_80405BBC & lbl_80406FD4);
            m = (m & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
            m = (m & ~lbl_80406FD8) | (lbl_80406FC4 & lbl_80406FD8);
            F(int, R, 0x78) = m;
            F(float, R, 0x7c) = zero;
            F(float, R, 0x80) = lbl_80405908;
            F(int, R, 0x8c) = 0;
            char* G = lbl_80405750;
            char* S = G + 4;
            char* t = F(char*, S, 0x30);
            int s8 = F(int, S, 8);
            F(int, S, 0xc) = F(int, t, 0xc);
            int t10 = F(int, t, 0x10);
            F(int, S, 0x14) = s8;
            F(int, S, 0x10) = t10;
            char* p;
            if (S) {
                int pos = F(int, S, 0xc);
                if ((unsigned)(pos + 0x18) < F(unsigned, S, 0x14)) {
                    p = F(char*, G, 4) + pos;
                    F(int, p, 4) = F(int, S, 0x10);
                    F(int, S, 0x10) = F(int, S, 0xc);
                    F(int, S, 0xc) = pos + 0x18;
                    F(int, p, 8) = pos + 0x18;
                    F(int, p, 0xc) = F(int, S, 0xc);
                } else
                    p = 0;
                if (p) {
                    F(int, p, 0x14) = 0;
                    F(char*, p, 0x10) = lbl_80344E50;
                    F(char*, p, 0) = S;
                }
            } else {
                p = (char*)operator new(0x18);
                F(char*, p, 0) = S;
                F(char*, p, 0x14) = S;
                F(char*, p, 0x10) = lbl_80344E50;
            }
            int r = 0;
            if (p) {
                fn_8021D378(G, p, S, R);
                if (F(int, p, 0x14) == 0) {
                    Release(p);
                    p = 0;
                }
                r = p != 0;
            }
            if (r) {
                F(float, o, 0x48) = F(float, R, 0x94);
                int k = F(int, R, 0x78) & lbl_80406FD8;
                if (k == lbl_80406FC4 || k == lbl_80406FC8) {
                    char* h = F(char*, R, 0x88);
                    switch (F(int, h, 0x14)) {
                    case 0: {
                        char* pp = h + 0x34;
                        if (F(int, h, 0x34) == 0)
                            pp = 0;
                        res = F(Vec3f, F(char*, pp, 0), 8);
                        break;
                    }
                    case 1:
                        res = F(Vec3f, h, 0x88);
                        break;
                    case 4:
                        res = F(Vec3f, h, 0x70);
                        break;
                    }
                }
            } else {
                float y = F(float, o, 0x48);
                y -= fn_8026D5E8(F(int, o, 4));
                F(float, o, 0x48) = y;
            }
            fn_80004020(R, 2);
        } else {
            float y = F(float, o, 0x48);
            y -= fn_8026D5E8(F(int, o, 4));
            F(float, o, 0x48) = y;
        }
    }
    return res;
}
