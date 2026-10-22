#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803D5FB8[];
extern F32 lbl_80405984;
extern F32 lbl_8038AE74[];
extern S32 lbl_8038AE70[];
void fn_80305AFC(char*);
void fn_80303674(char*);
float fn_8018C698(float, float);
void fn_8000FBA0(void*, void*);
char* fn_802B7C6C(float, int, int);
void fn_802BDD70(char*, int, char*, int, int, int, int, int);
void fn_802C0C7C(char*);
void fn_802C0E3C(char*);
void fn_803037E0(char*, int);
void fn_80303144(char*, float, int);
void fn_802BE39C(char*, char*, char*, void*, int);
}
struct Mtx44 { F32 m[16]; };
// out = a * b, affine (last column 0,0,0,1): rows 0-2 without translation, row 3 adds b's translation.
static inline Mtx44 MulAff(const Mtx44& a, const Mtx44& b) {
    Mtx44 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[4] + a.m[2] * b.m[8];
    r.m[1] = a.m[0] * b.m[1] + a.m[1] * b.m[5] + a.m[2] * b.m[9];
    r.m[2] = a.m[0] * b.m[2] + a.m[1] * b.m[6] + a.m[2] * b.m[10];
    r.m[4] = a.m[4] * b.m[0] + a.m[5] * b.m[4] + a.m[6] * b.m[8];
    r.m[5] = a.m[4] * b.m[1] + a.m[5] * b.m[5] + a.m[6] * b.m[9];
    r.m[6] = a.m[4] * b.m[2] + a.m[5] * b.m[6] + a.m[6] * b.m[10];
    r.m[8] = a.m[8] * b.m[0] + a.m[9] * b.m[4] + a.m[10] * b.m[8];
    r.m[9] = a.m[8] * b.m[1] + a.m[9] * b.m[5] + a.m[10] * b.m[9];
    r.m[10] = a.m[8] * b.m[2] + a.m[9] * b.m[6] + a.m[10] * b.m[10];
    r.m[12] = a.m[12] * b.m[0] + a.m[13] * b.m[4] + a.m[14] * b.m[8] + b.m[12];
    r.m[13] = a.m[12] * b.m[1] + a.m[13] * b.m[5] + a.m[14] * b.m[9] + b.m[13];
    r.m[14] = a.m[12] * b.m[2] + a.m[13] * b.m[6] + a.m[14] * b.m[10] + b.m[14];
    r.m[3] = 0.0f; r.m[7] = 0.0f; r.m[11] = 0.0f; r.m[15] = 1.0f;
    return r;
}
#define ZW(m, i) ((S32*)(m))[i] = z
static inline void Scale4(Mtx44* m, float sx, float sy, int z) {
    m->m[0] = sx; m->m[5] = sy;
    ZW(m, 1); ZW(m, 2); ZW(m, 3); ZW(m, 4); ZW(m, 6); ZW(m, 7); ZW(m, 8); ZW(m, 9); ZW(m, 11); ZW(m, 12); ZW(m, 13); ZW(m, 14);
    m->m[10] = 1.0f; m->m[15] = 1.0f;
}
static inline void Trans4(Mtx44* m, float tx, float ty, int z) {
    m->m[0] = 1.0f; m->m[5] = 1.0f; m->m[10] = 1.0f; m->m[15] = 1.0f;
    ZW(m, 1); ZW(m, 2); ZW(m, 3); ZW(m, 4); ZW(m, 6); ZW(m, 7); ZW(m, 8); ZW(m, 9); ZW(m, 11); ZW(m, 14);
    m->m[12] = tx; m->m[13] = ty;
}
// Update the 2D animated layers of the model p: per layer scroll/scale matrices, texture binds and
// the per-frame setup of the layer and cell slots.
extern "C" void fn_80303BC8(char* p, int unused, char* arg3) {
    char* tex = 0;
    int z = lbl_8038AE70[0];
    fn_80305AFC(p);
    fn_80303674(p);
    for (int k = 0; k < 8; k++) {}
    Mtx44 mats[8];
    Mtx44* mp = mats;
    char* sl = p + 0x204;
    for (int i = 0; i < F(int, p, 0x1dc); i++) {
        char* e = F(char*, p, 0x1d8) + i * 0x60;
        Scale4(mp, F(float, e, 0x18), F(float, e, 0x1c), z);
        float tx = fn_8018C698(F(float, p, 0x148) * F(float, e, 0x20), 1.0f);
        float ty = fn_8018C698(F(float, p, 0x148) * F(float, F(char*, p, 0x1d8) + i * 0x60, 0x24), 1.0f);
        Mtx44 t;
        Trans4(&t, tx, ty, z);
        Mtx44 prod = MulAff(*mp, t);
        fn_8000FBA0(mp, &prod);
        e = F(char*, p, 0x1d8) + i * 0x60;
        if (F(int, e, 0x14) == 3) {
            if (tex == 0) tex = fn_802B7C6C(lbl_80405984, 0, 0);
            fn_802BDD70(sl, 0, tex, F(unsigned char, e, 0xb), 1, 1, F(unsigned char, e, 0xf), F(unsigned char, e, 0x13));
        }
            mp++;
        sl += 0x1c;
    }
    int n2 = F(int, F(char*, F(char*, p, 0x40), 0x10), 4);
    if (n2 > 0) {
        char* c = p + 0x3ac;
        int n = n2;
        do { fn_802C0C7C(c); c += 4; } while (--n != 0);
    }
    for (int i = 0; i < F(int, p, 0x1dc); i++) fn_802C0C7C(p + 0x1f0 + i * 4);
    if (F(short, p, 0x43c) != 0) fn_802C0C7C(p + 0x438);
    fn_803037E0(p, n2);
    fn_80303144(p, lbl_8038AE74[0], 0);
    {
        Mtx44* mq = mats;
        char* sq = p + 0x204;
        char* hq = p + 0x1f0;
        for (int i = 0; i < F(int, p, 0x1dc); i++) {
            fn_802C0E3C(hq);
            hq += 4;
            fn_802BE39C(sq, arg3, lbl_803D5FB8, mq, 0);
            mq++;
            sq += 0x1c;
        }
    }
    for (int j = 0; j < n2; j++) {
        fn_802C0E3C(p + 0x3ac + j * 4);
        char* tb = F(char*, p, 0x40);
        char* arr = F(char*, tb, 0x10);
        int cnt = F(int, arr, 4);
        int k = j;
        while (k < 0) k += cnt;
        while (k >= cnt) k -= cnt;
        fn_802BE39C(p + 0x294 + j * 0x1c, arg3, lbl_803D5FB8, F(char*, F(char*, arr, 0), k * 4), 0);
    }
    if (F(short, p, 0x43c) != 0) {
        fn_802C0E3C(p + 0x438);
        Mtx44 id;
        for (int q = 0; q < 16; q++) id.m[q] = 0.0f;
        id.m[0] = 1.0f; id.m[5] = 1.0f; id.m[10] = 1.0f; id.m[15] = 1.0f;
        fn_802BE39C(p + 0x41c, arg3, lbl_803D5FB8, &id, 0);
    }
}
