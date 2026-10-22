// ppcdiff-run: --sane PPC_ARGS=a2=3
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000144=0x92100000,0x9210003c=0xffffff00,0x92100040=0x00ffffff,0x92100044=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000144=0x92100000,0x9210003c=0xffffffff,0x92100040=0xffffffff,0x92100044=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000,a2=2 PPC_POKE=0x92000144=0x92100000,0x9210003c=0x01020304,0x92100040=0x05060708,0x92100044=0x090a0b0c
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern const F32 lbl_8038AE30[4];        // child x offsets (in half extents)
extern const F32 lbl_8038AE40[4];        // child z offsets
float fn_802FA9B4(void*, float, float);  // terrain height at (x, z)
void fn_80300AD8(char*, int, char*, int);
}
// Fill the sample points of quadtree node `node` of a terrain patch (t; 0xc0-byte cells at +0x15c, 31-byte nodes
// at +0x144) for the square centred at (cx, cz) with half extent `half`: the four edge mid-points (+0x18, +0x24,
// +0, +0xc) and the four child centres (+0x30..) with their heights, the matching offset vectors zeroed; existing
// children are filled recursively and each quadrant is then linked (fn_80300AD8).
extern "C" void fn_8030329C(char* t, int node, float cx, float cz, float half)
{
    char* c = F(GP(char), t, 0x15c) + node * 0xc0;
    float z0 = cz - half;
    float h = fn_802FA9B4(t, cx, z0);
    F(F32, c, 0x18) = cx; F(F32, c, 0x1c) = h; F(F32, c, 0x20) = z0;
    float z1 = cz + half;
    h = fn_802FA9B4(t, cx, z1);
    F(F32, c, 0x24) = cx; F(F32, c, 0x28) = h; F(F32, c, 0x2c) = z1;
    float x0 = cx - half;
    h = fn_802FA9B4(t, x0, cz);
    F(F32, c, 0) = x0; F(F32, c, 4) = h; F(F32, c, 8) = cz;
    float x1 = cx + half;
    h = fn_802FA9B4(t, x1, cz);
    F(F32, c, 0xc) = x1; F(F32, c, 0x10) = h; F(F32, c, 0x14) = cz;
    for (int k = 0; k < 3; k++) {
        F(F32, c, 0x78 + k * 4) = 0.0f;
        F(F32, c, 0x84 + k * 4) = 0.0f;
        F(F32, c, 0x60 + k * 4) = 0.0f;
        F(F32, c, 0x6c + k * 4) = 0.0f;
    }
    float hh = half * 0.5f;
    char* n = F(GP(char), t, 0x144) + node * 0x1f;
    for (int q = 0; q <= 3; q++) {
        float x = hh * lbl_8038AE30[q] + cx;
        float z = hh * lbl_8038AE40[q] + cz;
        h = fn_802FA9B4(t, x, z);
        char* e = c + 0x30 + q * 0xc;
        F(F32, e, 4) = h;
        F(F32, e, 0) = x;
        F(F32, e, 8) = z;
        F(F32, e, 0x60) = 0.0f;
        F(F32, e, 0x64) = 0.0f;
        F(F32, e, 0x68) = 0.0f;
        int child = F(U8, n, 3 + q);
        if (child != 0xff) fn_8030329C(t, child, x, z, hh);
        fn_80300AD8(t, node, n, q & 0xff);
    }
}
