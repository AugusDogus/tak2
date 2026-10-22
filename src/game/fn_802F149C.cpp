#include "port/types.h"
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
extern const F32 lbl_8038A328[];
extern const F32 lbl_8038A330[];
extern F32 lbl_80405900;
extern Vec3f lbl_803D6148;
extern S32 lbl_803C5C6C[];
extern const F32 lbl_8037CBA8[];
extern const F32 lbl_8037CBAC[];
extern const F32 lbl_8037CBB0[];
extern const F32 lbl_8037CBB4[];
extern F32 lbl_80405908;
extern void fn_80204874(void*);
extern const F32 lbl_8037CBB8[];
extern void fn_80004020(void*, int);
extern int lbl_80405BC0, lbl_80406FC8, lbl_80405BBC, lbl_80405BC8, lbl_80405BF4, lbl_80406FC4;
extern int lbl_80406FD4, lbl_80406FBC, lbl_80406FD0, lbl_80406FAC, lbl_80406FD8, lbl_80406FC0, lbl_80406FCC;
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
extern "C" float fn_802F149C(Vec3f* outv, U16* outid, float x, float z, float y0, float dy)
{
    int R[48];
    float zero = lbl_8038A328[0];
    R[0] = lbl_803C5CAC[0]; R[1] = lbl_803C5CAC[1]; R[2] = lbl_803C5CAC[2]; R[3] = lbl_803C5CAC[3];
    R[4] = lbl_80405BBC | lbl_80405BC8;
    R[5] = lbl_80405BC0;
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
    F(float, R, 0x60) = x;
    F(float, R, 0x64) = y0 + dy;
    F(float, R, 0x68) = z;
    F(float, R, 0x6c) = zero;
    F(float, R, 0x70) = lbl_8038A330[0];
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
    if (!r) {
        *outv = lbl_803D6148;
        *outid = (unsigned short)-1;
        fn_80004020(R, 2);
        return y0;
    }
    int k = F(int, R, 0x78) & lbl_80406FD8;
    if (k == lbl_80406FC4 || k == lbl_80406FC8) {
        char* h = F(char*, R, 0x88);
        switch (F(int, h, 0x14)) {
        case 0: {
            char* pp = h + 0x34;
            if (F(int, h, 0x34) == 0)
                pp = 0;
            *outv = F(Vec3f, F(char*, pp, 0), 8);
            break;
        }
        case 1:
            *outv = F(Vec3f, h, 0x88);
            break;
        case 4:
            *outv = F(Vec3f, h, 0x70);
            break;
        }
    }
    unsigned short id;
    int k2 = F(int, R, 0x78) & lbl_80406FD8;
    if (k2 == lbl_80406FC4 || k2 == lbl_80406FC8) {
        char* h2 = F(char*, R, 0x88);
        switch (F(int, h2, 0x14)) {
        case 0: {
            char* pp = h2 + 0x34;
            if (F(int, h2, 0x34) == 0)
                pp = 0;
            id = F(unsigned short, F(char*, pp, 0), 4);
            break;
        }
        case 1: {
            char* found = 0;
            for (char* o3 = F(char*, p, 0x14); o3; o3 = F(char*, o3, 0x28)) {
                for (char* mm = F(char*, o3, 0x1c); mm; mm = F(char*, mm, 0x28)) {
                    if (F(char*, mm, 0x1c) == h2) {
                        found = o3;
                        goto done;
                    }
                }
            }
        done:
            char* ow = F(char*, found, 0x18);
            if ((F(int, ow, 0) & lbl_803C5C6C[1]) == lbl_803C5C6C[0])
                id = F(unsigned short, F(char*, h2, 0x1c), 0x58);
            else
                id = 0xffff;
            break;
        }
        default:
            id = 0xffff;
            break;
        }
    } else
        id = 0xffff;
    *outid = id;
    fn_80004020(R, 2);
    return F(float, R, 0x94);
}
