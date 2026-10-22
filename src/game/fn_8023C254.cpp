#include "port/types.h"
#include "game/vtab.h"
extern "C" const float lbl_80380424[]; extern "C" const float lbl_80380428[];
struct Ob {
    char d[0x30];
    VS8(f0)
    VS8(f1)
    VS5(f2)
    virtual void s21();
};
struct Ob2 : Ob { F32 f34, f38, f3c; F32 f40, f44, f48, f4c, f50, f54, f58, f5c, f60; char pad[0x80 - 0x64]; GP(char) p80; };
extern "C" void fn_8023C254(Ob2* o) {
    char* t = o->p80 + 0x10;
    F32* s = &o->f40;
    float z = lbl_80380424[0];
    *(F32*)t = s[0];
    *(F32*)(t + 4) = s[1];
    *(F32*)(t + 8) = s[2];
    *(F32*)(t + 0xc) = z;
    *(F32*)(t + 0x10) = s[3];
    *(F32*)(t + 0x14) = s[4];
    *(F32*)(t + 0x1c) = z;
    *(F32*)(t + 0x18) = s[5];
    *(F32*)(t + 0x20) = s[6];
    *(F32*)(t + 0x24) = s[7];
    *(F32*)(t + 0x38) = z;
    *(F32*)(t + 0x28) = s[8];
    *(F32*)(t + 0x2c) = z;
    *(F32*)(t + 0x30) = z;
    *(F32*)(t + 0x34) = z;
    *(F32*)(t + 0x3c) = lbl_80380428[0];
    F32* s2 = &o->f34;
    char* t2 = o->p80 + 0x10;
    *(F32*)(t2 + 0x30) = s2[0];
    *(F32*)(t2 + 0x34) = s2[1];
    *(F32*)(t2 + 0x38) = s2[2];
    o->s21();
}
