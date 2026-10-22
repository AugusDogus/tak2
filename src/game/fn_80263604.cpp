#include "port/types.h"
// ppcdiff-run: PPC_SEEDSTUB=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_803826B8[];
extern char lbl_80381FF0[];
extern S32 lbl_804070D0;
char* fn_80191044(void*, const void*, int);
void* memset(void*, int, unsigned);
void fn_80263E40(void*, char*);  // out a2=8
int DVDConvertPathToEntrynum(char*);
int fn_8019E38C(int, void*);
void* fn_801BA0CC(int, int);
int fn_80310480(int, void (*)(void), void*);
void fn_80263D68(void);
void fn_8026390C(void*, int);
float fn_80262494(void);
int fn_8026B3FC(float f);   // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
void fn_80313C00(int, int, int, int, int, int, int, int);
void fn_80312BF8(int, int);
void fn_80312C44(int, void*);
void fn_80312AD8(int, int);
void fn_80312B9C(int, int);
}
extern "C" char* fn_80263604(char* o, const char* name, void* path)
{
    F(char*, o, 0x28) = lbl_803826B8;
    fn_80191044(o, name, 0x1f);
    int zero = 0;
    char* a = o + 0x30;
    F(int, o, 0x20) = zero;
    F(int, o, 0x1c4) = zero;
    F(int, o, 0x1c8) = zero;
    F(int, o, 0x1cc) = zero;
    F(int, o, 0x1d0) = zero;
    F(int, o, 0x1c0) = zero;
    F(int, o, 0x1d4) = zero;
    F(int, o, 0x1d8) = zero;
    F(unsigned char, o, 0x1f) = 0;
    F(char*, o, 0x28) = lbl_80381FF0;
    memset(a, 0, 0x90);
    memset(o + 0xc0, 0, 0x90);
    char buf[0x100];
    fn_80263E40(path, buf);
    int n = DVDConvertPathToEntrynum(buf);
    F(int, o, 0x24) = n;
    if (n == -1)
        return o;
    F(int, o, 0xa0) = zero;
    F(int, o, 0xa4) = zero;
    F(int, o, 0xb8) = zero;
    F(int, o, 0x9c) = zero;
    F(int, o, 0xa8) = zero;
    F(int, o, 0xac) = zero;
    F(int, o, 0xb0) = zero;
    F(int, o, 0xb4) = zero;
    F(int, o, 0x6c) = zero;
    int ok = 0;
    if (fn_8019E38C(n, a)) {
        F(int, o, 0xa0) = 1;
        F(char*, a, 0x2c) = a;
        F(int, o, 0x98) = 0xf00000;
        F(char*, o, 0xbc) = o;
        void* p = fn_801BA0CC(0x4000, 0x20);
        ok = 1;
        F(void*, o, 0x6c) = p;
        if (!p)
            ok = 0;
    }
    if (!ok)
        return o;
    char* b = o + 0xc0;
    F(int, o, 0x130) = 0;
    F(int, o, 0x134) = 0;
    F(int, o, 0x148) = 0;
    F(int, o, 0x12c) = 0;
    F(int, o, 0x138) = 0;
    F(int, o, 0x13c) = 0;
    F(int, o, 0x140) = 0;
    F(int, o, 0x144) = 0;
    F(int, o, 0xfc) = 0;
    ok = 0;
    if (fn_8019E38C(F(int, o, 0x24), b)) {
        ok = 1;
        F(int, o, 0x130) = 1;
        F(char*, b, 0x2c) = b;
        F(int, o, 0x128) = 0xf04000;
        F(char*, o, 0x14c) = o;
        void* p = fn_801BA0CC(0x4000, 0x20);
        ok = 1;
        F(void*, o, 0xfc) = p;
        if (!p)
            ok = 0;
    }
    if (!ok)
        return o;
    int h = fn_80310480(0x1f, fn_80263D68, o);
    F(int, o, 0x1c0) = h;
    if (!h)
        return o;
    F(int, o, 0x1b8) = 0;
    F(int, o, 0x1bc) = F(int, o, 0x64);
    fn_8026390C(o + 0x30, 0x60);
    int hh = F(int, o, 0x1c0);
    float f = fn_80262494();
    int r = fn_8026B3FC(f);
    int m = lbl_804070D0 * r / -10000;
    fn_80313C00(hh, 0, m, -0x388, -0x388, 0x40, 0x7f, 0);
    short s[8];
    s[0] = 1;
    s[5] = -1;
    s[6] = 0x1e0;
    s[7] = 2;
    s[1] = 0;
    s[2] = 0x1e0;
    s[3] = 2;
    s[4] = 0x1e0;
    fn_80312BF8(F(int, o, 0x1c0), 1);
    fn_80312C44(F(int, o, 0x1c0), s);
    fn_80312AD8(F(int, o, 0x1c0), 1);
    fn_80312B9C(F(int, o, 0x1c0), 0);
    F(int, o, 0x1b0) = 0;
    F(int, o, 0x1b4) = -1;
    F(int, o, 0x20) = 1;
    return o;
}
