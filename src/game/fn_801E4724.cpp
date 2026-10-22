#include "port/types.h"
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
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
extern const F32 lbl_8037CBA4[];
extern const F32 lbl_8037CBA8[];
extern const F32 lbl_8037CBAC[];
extern const F32 lbl_8037CBB0[];
extern const F32 lbl_8037CBB4[];
extern F32 lbl_80405908;
extern void fn_80204874(void*);
extern const F32 lbl_8037CBB8[];
extern void fn_80004020(void*, int);
extern S32 lbl_80405BBC, lbl_80405BC8, lbl_80405BEC, lbl_80405BF4, lbl_80406FC4;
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
extern "C" void fn_801E4724(char* o)
{
    fn_80204874(o);
    if (((Own*)o)->Q54())
        return;
    int R[48];
    float zero = lbl_8037CBA4[0];
    int c0 = lbl_803C5CAC[0], c1 = lbl_803C5CAC[1], c2 = lbl_803C5CAC[2], c3 = lbl_803C5CAC[3];
    R[0] = c0; R[1] = c1; R[2] = c2; R[3] = c3;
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
    F(float, R, 0x60) = F(float, o, 0x34);
    F(float, R, 0x64) = F(float, o, 0x38) + lbl_8037CBB0[0];
    F(float, R, 0x68) = F(float, o, 0x3c);
    F(float, R, 0x6c) = zero;
    F(float, R, 0x70) = lbl_8037CBAC[0];
    F(float, R, 0x74) = zero;
    int m = ((lbl_80406FBC & lbl_80406FD4) & ~lbl_80406FD0) | (lbl_80406FAC & lbl_80406FD0);
    m = m & ~lbl_80406FD8;
    F(int, R, 0x78) = m | (lbl_80406FC4 & lbl_80406FD8);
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
    F(int, o, 0x500) = r;
    if (r)
        F(unsigned, F(char*, o, 0x80), 0x104) = F(unsigned, F(char*, o, 0x80), 0x104) | 0x10000000u;
    else
        F(unsigned, F(char*, o, 0x80), 0x104) = F(unsigned, F(char*, o, 0x80), 0x104) & ~0x10000000u;
    if (F(int, o, 0x500) != 0) {
        float y = F(float, o, 0x38);
        float hit = F(float, R, 0x94);
        float out;
        if (y < hit) {
            F(float, o, 0x38) = hit;
            if (F(int, o, 0x270) == 0) {
                const F32* M = (const F32*)(o + 0x40);
                Vec3f v = F(Vec3f, o, 0x288);
                float wx = v.y * M[3];
                wx = v.x * M[0] + wx;
                wx = v.z * M[6] + wx;
                float wy = v.y * M[4];
                wy = v.x * M[1] + wy;
                wy = v.z * M[7] + wy;
                float wz = v.y * M[5];
                wz = v.x * M[2] + wz;
                wz = v.z * M[8] + wz;
                Vec3f np(wx + F(float, o, 0x34), wy + hit, wz + F(float, o, 0x3c));
                F(Vec3f, o, 0x27c) = np;
            }
            F(float, o, 0x524) = F(float, o, 0x38);
        } else {
            float lim = hit + lbl_8037CBB4[0];
            if (y > lim) {
                F(int, o, 0x500) = 0;
                F(unsigned, F(char*, o, 0x80), 0x104) = F(unsigned, F(char*, o, 0x80), 0x104) & ~0x10000000u;
                F(float, o, 0x524) = F(float, o, 0x38);
            }
        }
    } else
        F(float, o, 0x524) = lbl_8037CBB8[0];
    fn_80004020(R, 2);
}
