#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct L { GP(char) base; char pad[8]; S32 head; S32 tail; };
struct NB { char pad[0x10]; virtual void D(int); };
struct N : NB { };
extern "C" {
extern GP(char) lbl_80405750;
extern S32 lbl_803C5C9C[];
extern const F32 lbl_8037CD38[];
extern const F32 lbl_8037CD3C[];
extern const F32 lbl_8037CD40[];
extern S32 lbl_80405BBC, lbl_80405BC8, lbl_80405BEC, lbl_80405BD8;
extern S32 lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
extern char lbl_80344E68[], lbl_80384B70[], lbl_80344E50[];
void fn_8021D378(void*, void*, void*, void*);  // in a4=36
void fn_8002E9AC(void*, int);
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
extern "C" int fn_801F6068(char* o, F32* v, float f)
{
    int R[40];
    float k = lbl_8037CD38[0];
    v[1] = k;
    int c0 = lbl_803C5C9C[0], c1 = lbl_803C5C9C[1], c2 = lbl_803C5C9C[2], c3 = lbl_803C5C9C[3];
    R[0] = c0; R[1] = c1; R[2] = c2; R[3] = c3;
    R[4] = lbl_80405BBC | lbl_80405BC8;
    R[5] = lbl_80405BEC;
    R[6] = lbl_80405BBC; R[7] = lbl_80405BD8; R[8] = lbl_80405BBC;
    R[9] = 0; R[10] = 0;
    R[11] = (int)((char*)R + 0x5c);
    R[12] = (int)lbl_80384B70;
    R[13] = 1;
    R[14] = (int)lbl_80344E68;
    R[15] = (int)((char*)R + 0x5c);
    R[16] = 0; R[17] = 0; R[18] = 0; R[19] = 0; R[20] = 0; R[21] = 0;
    R[22] = -1;
    R[23] = 1;
    float px = F(float, o, 0x34) + v[0] * f;
    float py = F(float, o, 0x38) + v[1] * f;
    float pz = F(float, o, 0x3c) + v[2] * f;
    F(float, R, 0x60) = px;
    F(float, R, 0x64) = py;
    F(float, R, 0x64) = F(float, R, 0x64) + lbl_8037CD3C[0];
    F(float, R, 0x68) = pz;
    F(float, R, 0x6c) = k;
    F(float, R, 0x70) = lbl_8037CD40[0];
    F(float, R, 0x74) = k;
    int m = ((lbl_80406FBC & lbl_80406FD4) & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
    m = m & ~lbl_80406FD8;
    F(int, R, 0x78) = m | (lbl_80406FCC & lbl_80406FD8);
    F(float, R, 0x7c) = k;
    F(float, R, 0x80) = lbl_8037CD3C[0];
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
    int result = 1;
    if (p) {
        fn_8021D378(G, p, S, R);
        if (F(int, p, 0x14) == 0) {
            Release(p);
            p = 0;
        }
        result = p == 0;
    }
    fn_8002E9AC(R, 2);
    return result;
}
