#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
inline void* operator new(unsigned, void* p) { return p; }
extern "C" { extern char lbl_8037F5A8[]; extern F32 lbl_80405714; extern F32 lbl_80405710; extern const F32 lbl_8037EF24[]; extern const F32 lbl_8037EF28[]; extern const F32 lbl_8037EF2C[]; extern const F32 lbl_8037EF30[]; }
struct E { char c[4]; E() {} };
struct O {
    S32 a, b, c; GP(char) vt; char pad[0x10 - 0x10 + 0]; E e[12]; char pad2[0x100];
    O() {
        c = 0; vt = lbl_8037F5A8; a = 0; b = 0;
        float f0 = lbl_80405714;
        float f12 = lbl_80405710;
        float f13 = lbl_8037EF24[0];
        float f10 = lbl_8037EF28[0];
        float f9 = lbl_8037EF2C[0];
        float f11 = lbl_8037EF30[0];
        int zero = 0;
        char* r9 = (char*)this + 0x2c;
        char* r11 = (char*)this + 0x44;
        F(float, this, 0x14) = f0;
        F(float, this, 0x20) = f10;
        float nf = -f12;
        F(float, this, 0x24) = f9;
        F(float, this, 0x28) = f11;
        F(int, this, 0x7c) = zero;
        F(int, this, 0x10) = zero;
        F(float, this, 0x18) = f12;
        F(float, this, 0x1c) = f13;
        F(int, this, 0x5c) = zero;
        F(float, this, 0x80) = f13;
        F(int, this, 0x78) = zero;
        F(float, this, 0x2c) = f13;
        F(float, r9, 8) = nf;
        F(float, r9, 4) = f13;
        F(float, this, 0x44) = f13;
        F(float, r11, 8) = f13;
        F(float, r11, 4) = f13;
    }
};
extern "C" O* fn_80210EEC(void* p) { return new (p) O; }
