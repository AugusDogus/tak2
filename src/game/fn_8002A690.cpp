#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern char lbl_80347374[], lbl_80347384[], lbl_80347394[];
extern U8 lbl_80390D50[];          // 35 entries of two [lo, hi] ranges
extern F32 lbl_803473A0[], lbl_803473A4[];
int fn_802AB650(void*, void*);
int fn_800875B8(const char*);
char* fn_8002F040(int*, int, void*, void*, int);   // in a1=1
int fn_8018F71C(const char*);                 // atoi
int fn_8018E650(char*, const char*, ...);     // sprintf
char* fn_801D5A28(const char*);
void fn_8008D7F0(void*, Vec3f*);
void fn_800922E4(void*, float);
void fn_8023AF58(void*, float);
}

#define Show(buf, fmt, j, v) do { \
    fn_8018E650(buf, fmt, j); \
    char* o_ = fn_801D5A28(buf); \
    if (o_) fn_8008D7F0(o_, v); \
} while (0)

static inline bool Dead(char* o) {
    int d = 0;
    if (F(S32, o, 0x8c) != 0 && F(S32, o, 0x90) <= 0) d = 1;
    return d != 0;
}

static inline void Range(char* buf, Vec3f* v, unsigned char* tl, unsigned char* th, int o, int m, int n) {
    int lo = tl[o], hi = th[o];
    if (lo <= m && hi >= m) {
        int j = hi;
        if (j > 0 && j >= lo) {
            do Show(buf, lbl_80347394, j, v); while (--j > 0 && j >= tl[o]);
        }
        j = m - 0x14;
        if (j > 0 && j > n - 0x1a) {
            int lim = m - 0x1b;
            do Show(buf, lbl_80347394, j, v); while (--j > 0 && j > lim);
        }
        for (j = th[o] - 1; j > 0; j--) {
            fn_8018E650(buf, lbl_80347394, j);
            char* o = fn_801D5A28(buf);
            if (o && !Dead(o)) {
                fn_800922E4(o, lbl_803473A0[0]);
                fn_8023AF58(o, lbl_803473A0[0]);
            }
        }
    }
}

// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=0
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=3
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=18
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=49
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=72
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=100
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=110
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=134
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=142
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=200
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=0
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=5
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=40
// ppcdiff-run: PPC_RET=fn_8002F040=0
// ppcdiff-run: PPC_RET=fn_802AB650=1,fn_8018F71C=49,fn_8002F040=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100094=0x92200000,0x92200020=0x57000000
// ppcdiff-run: PPC_RET=fn_802AB650=0,fn_8018F71C=5,fn_8002F040=0x92000000 PPC_POKE=0x92000080=0x92100000,0x92100094=0x92200000,0x92200020=0x57000000
// Script: show/clear numbered objects (name + number) over the ranges of table lbl_80390D50.
extern "C" void fn_8002A690(void* a, void* b) {
    PORT_TEMP0(char, buf[16]);
    PORT_TEMP0(S32, type);
    int mode = fn_802AB650(a, b);
    void* ent = F(GP(void), a, 0xc8);
    type = fn_800875B8(lbl_80347374);
    char* t = fn_8002F040(&type, 1, ent, 0, 0);
    if (!t) return;
    char* d = F(GP(char), F(GP(char), t, 0x80), 0x94);
    if (F(U8, d, 0x20) == 0x57) fn_8002F040(&type, 1, ent, t, 0);
    PORT_TEMP0(Vec3f, v);
    Vec3f* pv = &v;
    pv->x = lbl_803473A0[0]; pv->y = lbl_803473A4[0]; pv->z = lbl_803473A0[0];
    int n = fn_8018F71C(d + 0x29);
    int m = n + 1;
    if (mode) {
        unsigned char* p0 = lbl_80390D50;
        unsigned char* p1 = lbl_80390D50 + 1;
        unsigned char* p2 = lbl_80390D50 + 2;
        unsigned char* p3 = lbl_80390D50 + 3;
        for (int i = 0; i <= 0x22; i++) {
            int o = i * 4;
            if ((p0[o] <= m && p1[o] >= m) || (p2[o] <= m && p3[o] >= m)) Show(buf, lbl_80347384, i, pv);
            Range(buf, pv, p0, p1, o, m, n);
            Range(buf, pv, p2, p3, o, m, n);
        }
    } else {
        for (int j = m; j > n - 1; j--) Show(buf, lbl_80347394, j, pv);
    }
}
