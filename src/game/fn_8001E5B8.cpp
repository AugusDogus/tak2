#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_RET=fn_802AB650=1,fn_801CDEFC=0 PPC_RETSEQ=fn_801CC020=0x92600000/0x92600010/0x92600020/0 PPC_POKE=a1+0xc8=0x92700000,0x92700034=0x3f800000,0x92700038=0x40000000,0x9270003c=0x41100000,0x92700040=0xc0a00000,0x92600000=0x3f800000,0x92600004=0,0x92600008=0x41100000,0x92600010=0x41100000,0x92600014=0,0x92600018=0x3f800000,0x92600020=0x40a00000,0x92600024=0x40a00000,0x92600028=0x40a00000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404E04;   // meters HUD
extern GP(char) lbl_80405778;   // object lists
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);
char* fn_802AB73C(void*, void*, S32*);

extern char lbl_8034685C[];   // "%s%d"
extern char lbl_803D53E4[];   // named point table
extern S32 lbl_80405F88;      // random seed
extern F32 lbl_803469EC[], lbl_803469F0[];
int fn_8018E650(char*, const char*, ...);     // sprintf
Vec3f* fn_801CC020(void*, const char*, int);  // find named point
int fn_801CDEFC(S32*, int, int);              // random int in [lo, hi]
}

// Script (name, skipNearest): collect points name1..name10, optionally drop the one nearest
// the caller, and push a random one.
extern "C" void fn_8001E5B8(char* a, void* b) {
    Vec3f r(lbl_803469EC[0], lbl_803469EC[0], lbl_803469EC[0]);
    Vec3f* pr = &r;
    int pad;
    int own;
    char* name = fn_802AB73C(a, b, &own);
    int skip = fn_802AB650(a, b) != 0;
    int n = 0;
    Vec3f pts[10];
    if (n <= 9) do {
        char buf[0x100];
        fn_8018E650(buf, lbl_8034685C, name, n + 1);
        Vec3f* p = fn_801CC020(lbl_803D53E4, buf, 0);
        if (!p) break;
        pts[n++] = *p;
    } while (n <= 9);
    if (skip) {
        char* self = F(char*, a, 0xc8);
        float best = lbl_803469F0[0];
        int bi = -1;
        int i;
        for (i = 0; i < n; i++) {
            Vec3f d = pts[i] - F(Vec3f, self, 0x34);
            float dd = (d * d).Ref().Sum();
            if (dd < best) { best = dd; bi = i; }
        }
        for (i = bi + 1; i < n; i++) pts[i - 1] = pts[i];
        n--;
    }
    *pr = pts[fn_801CDEFC(&lbl_80405F88, 0, n - 1)];
    if (own && name) delete[] name;
    fn_802AB5A4(a, b, r.x);
    fn_802AB5A4(a, b, pr->y);
    fn_802AB5A4(a, b, pr->z);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600000=0x41200000,0x92600004=0,0x92600008=0,0x92610000=0x3f800000,0x92610004=0,0x92610008=0,0x92620000=0x40000000,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_801CC020=0x92600000/0x92610000/0x92620000/0 PPC_RET=fn_802AB650=1 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600000=0x41200000,0x92600004=0,0x92600008=0,0x92610000=0x3f800000,0x92610004=0,0x92610008=0,0x92620000=0x40000000,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_801CC020=0x92600000/0x92610000/0x92620000/0 PPC_RET=fn_802AB650=0 PPC_AFTER=fn_802AB73C:a3+0=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600000=0x41200000,0x92600004=0,0x92600008=0,0x92610000=0x3f800000,0x92610004=0,0x92610008=0,0x92620000=0x40000000,0x92620004=0,0x92620008=0 PPC_RETSEQ=fn_801CC020=0x92600000/0 PPC_RET=fn_802AB650=1,fn_802AB73C=0 PPC_AFTER=fn_802AB73C:a3+0=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600000=0x41200000,0x92600004=0,0x92600008=0,0x92610000=0x3f800000,0x92610004=0,0x92610008=0,0x92620000=0x40000000,0x92620004=0,0x92620008=0 PPC_RET=fn_801CC020=0x92600000,fn_802AB650=1 PPC_AFTER=fn_802AB73C:a3+0=1
