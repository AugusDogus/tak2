#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct P { S32 a, b; };
extern "C" { extern P lbl_8035FF84[]; int fn_80054618(void*, int, int); }
extern "C" int fn_80119BE8(char* t, int i) {
    int r;
    if (!F(int, t, 0x8)) r = 0;
    else r = fn_80054618(F(void*, t, 0x4), lbl_8035FF84[i].a, lbl_8035FF84[i].b);
    return r;
}
