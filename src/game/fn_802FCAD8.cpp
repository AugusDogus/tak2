#include "port/types.h"
struct A { GP(void) data; S32 count, cap, grow, clr, f14; };
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern F32 lbl_8038A864[];
void* __builtin_new(unsigned);
void* __builtin_vec_new(unsigned);
}
extern "C" char* fn_802FCAD8(char* o) {
    int one = 1;
    A* a0 = (A*)__builtin_new(0x18);
    int z = 0;
    int c8 = 8;
    a0->data = __builtin_vec_new(0x20);
    int c10 = 10;
    F(A*, o, 0) = a0;
    F(int, o, 4) = one;
    a0->grow = c8;
    a0->count = z;
    a0->cap = c8;
    a0->clr = z;
    a0->f14 = z;
    A* a1 = (A*)__builtin_new(0x18);
    a1->data = __builtin_vec_new(0x28);
    F(A*, o, 0x10) = a1;
    a1->count = z;
    a1->cap = c10;
    a1->grow = one;
    a1->clr = z;
    a1->f14 = z;
    F(int, o, 0x14) = one;
    int two = 2;
    F(int, o, 0x18) = two;
    F(char*, o, 0x3c) = o + 0x64;
    F(char*, o, 0x38) = o + 0x40;
    F(int, o, 0x70) = two;
    F(char*, o, 0x94) = o + 0xbc;
    F(char*, o, 0x90) = o + 0x98;
    A* a2 = (A*)__builtin_new(0x18);
    int c4 = 4;
    a2->data = __builtin_vec_new(0x10);
    F(A*, o, 0xe0) = a2;
    a2->grow = c4;
    a2->count = z;
    a2->cap = c4;
    a2->clr = z;
    a2->f14 = z;
    F(int, o, 0xe4) = one;
    A* a3 = (A*)__builtin_new(0x18);
    a3->data = __builtin_vec_new(4);
    float k = lbl_8038A864[0];
    a3->grow = one;
    F(A*, o, 0x144) = a3;
    a3->count = z;
    a3->cap = one;
    a3->clr = z;
    a3->f14 = z;
    F(int, o, 0x148) = z;
    F(float, o, 0x154) = k;
    F(int, o, 0x2cc) = z;
    F(float, o, 0xe8) = k;
    F(float, o, 0xec) = k;
    F(int, o, 0x294) = z;
    F(float, o, 0x140) = k;
    F(float, o, 0x13c) = k;
    F(float, o, 0x138) = k;
    return o;
}
