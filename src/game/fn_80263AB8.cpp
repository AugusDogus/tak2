#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
#include "game/vtab.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Y { char pad[0x28]; VS1(a) virtual void Done(); };
struct Blk96 { S32 w[24]; };
struct S28 { S32 w[10]; };
extern "C" {
extern const F64 lbl_80381CE8[];
extern const F32 lbl_80381CE0[];
extern F32 lbl_80405790[1];
void* memset(void*, int, unsigned);
void DCFlushRange(void*, unsigned);
void DCInvalidateRange(void*, unsigned);
void fn_8026347C(void*);
void fn_80312D54(void*, void*);
void fn_80312DF8(void*, void*);
void fn_8026390C(void*, int);
void fn_80263A00(void*);
}
extern "C" void fn_80263AB8(int st, char* ctx)
{
    char* x = F(char*, ctx, 0x2c);
    char* y = F(char*, x, 0x8c);
    F(int, x, 0x74) = 0;
    if (st < 0) {
        if (st == -1)
            F(int, y, 0x1d4) = 0x11;
        if (F(int, y, 0x1d0))
            fn_8026347C(y);
        return;
    }
    if (F(unsigned, x, 0x64) < F(unsigned, x, 0x60)) {
        memset(F(char*, x, 0x3c) + F(unsigned, x, 0x64), 0, F(unsigned, x, 0x60) - F(unsigned, x, 0x64));
        DCFlushRange(F(void*, x, 0x3c), 0x4000);
        DCInvalidateRange(F(void*, x, 0x3c), 0x4000);
    }
    F(int, x, 0x6c) = 1;
    if (F(int, y, 0x1c4) == 0) {
        unsigned short buf[7];
        memset(buf, 0, 0xe);
        F(int, y, 0x1c4) = 1;
        F(Blk96, y, 0x150) = F(Blk96, F(char*, x, 0x3c), 0);
        S28 s;
        char* sp = (char*)&s;
        for (int i = 0; i < 8; i++)
            F(int, sp, i * 4) = F(int, y, 0x16c + i * 4);
        F(unsigned short, sp, 0x20) = F(unsigned short, y, 0x18c);
        F(unsigned short, sp, 0x22) = F(unsigned short, y, 0x18e);
        F(unsigned short, sp, 0x24) = F(unsigned short, y, 0x190);
        F(unsigned short, sp, 0x26) = F(unsigned short, y, 0x192);
        float fv = (float)F(unsigned, y, 0x158) / lbl_80405790[0] * lbl_80381CE0[0];
        unsigned u;
        if (!(fv >= lbl_80381CE8[0]))
            u = (int)fv;
        else
            u = (int)(fv - lbl_80381CE8[0]) ^ 0x80000000;
        buf[1] = u;
        buf[0] = u >> 16;
        fn_80312D54(F(void*, y, 0x1c0), sp);
        fn_80312DF8(F(void*, y, 0x1c0), buf);
        fn_8026390C(y + 0x30, 0x4000);
        fn_8026390C(y + 0xc0, 0x4000);
    } else {
        if (F(int, x, 0x78) == 0)
            fn_80263A00(x);
        if (F(int, y, 0x1d8) > 0) {
            int c = F(int, y, 0x1d8) - 1;
            F(int, y, 0x1d8) = c;
            if (c == 0 && F(int, y, 0x1d0))
                ((Y*)y)->Done();
        }
    }
}
