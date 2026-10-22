// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=2
// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=f1=1000.0
// ppcdiff-run: --sane PPC_ARGS=f1=-1000.0 PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
// Rim contact candidate of a wheel (w) written into a contact record (hit, kind 4): the offset between the scaled
// wheel point ((+0x198 + +0x1a4) * +0x1b0) and the scaled hub (+0x18c * +0x1bc) goes to hit+0x18, its height
// replaced by the wheel's +0x154. If that offset, divided by the half axes +0x140 / +0x148, lies outside the
// circle of radius +0x154 + margin, 0 is returned. Otherwise the side range (z * +0x24 -+ +0x9c) is written to
// outA / outB, the record gets the wheel point (+0), depth 0 (+0x24) and the offset taken through the transpose
// of +0x168 (+0xc), and 1 is returned.
extern "C" int fn_800ECE60(char* w, F32* outA, F32* outB, char* hit, float margin)
{
    F(U8, hit, 0x28) = 4;
    float px = F(F32, w, 0x198) + F(F32, w, 0x1a4);
    float py = F(F32, w, 0x19c) + F(F32, w, 0x1a8);
    float pz = F(F32, w, 0x1a0) + F(F32, w, 0x1ac);
    float dx = px * F(F32, w, 0x1b0) - F(F32, w, 0x18c) * F(F32, w, 0x1bc);
    float dy = py * F(F32, w, 0x1b4) - F(F32, w, 0x190) * F(F32, w, 0x1c0);
    float dz = pz * F(F32, w, 0x1b8) - F(F32, w, 0x194) * F(F32, w, 0x1c4);
    F(F32, hit, 0x18) = dx;
    F(F32, hit, 0x1c) = dy;
    F(F32, hit, 0x20) = dz;
    float r = F(F32, w, 0x154);
    F(F32, hit, 0x1c) = r;
    r = r + margin;
    float z = F(F32, hit, 0x20);
    float ez = z / F(F32, w, 0x148);
    float ex = F(F32, hit, 0x18) / F(F32, w, 0x140);
    if (OGt(ex * ex + ez * ez, r * r)) return 0;
    float side = z * F(F32, w, 0x24);
    *outA = side;
    *outB = side + F(F32, w, 0x9c);
    *outA = *outA - F(F32, w, 0x9c);
    U32 w1 = F(U32, w, 0x19c), w0 = F(U32, w, 0x198), w2 = F(U32, w, 0x1a0);
    F(U32, hit, 4) = w1;
    F(U32, hit, 8) = w2;
    F(F32, hit, 0x24) = 0.0f;
    F(U32, hit, 0) = w0;
    float x = F(F32, hit, 0x18), y = F(F32, hit, 0x1c);
    z = F(F32, hit, 0x20);
    F32* m = (F32*)(w + 0x168);
    float ox = z * m[2] + (x * m[0] + y * m[1]);
    float oy = z * m[5] + (x * m[3] + y * m[4]);
    float oz = z * m[8] + (x * m[6] + y * m[7]);
    F(F32, hit, 0xc) = ox;
    F(F32, hit, 0x14) = oz;
    F(F32, hit, 0x10) = oy;
    return 1;
}
