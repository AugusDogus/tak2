// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern F32 lbl_80406F88;                 // degrees -> radians
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
}
// Initialises a water ripple source (o): identity matrix at +0, id (+0x44), lifetime (+0x48), age 0 (+0x4c),
// position (+0x50), scale 0.5 (+0x5c), an angle (+0x68) and a turn rate (+0x6c), each a base value plus a random
// spread and converted to radians, the fade-in end (+0x70 = life - in), the hold end (+0x74 = life - in - out),
// the start size (+0x78) and its growth rate (+0x7c), the start alpha (+0x8c) and the owner word (+0x98).
// The original also computes the later size / alpha stage values (+0x80..+0x94 except +0x8c) and then clears them;
// only the cleared values are kept here. Returns o.
extern "C" char* fn_803040FC(char* o, int id, Vec3f* pos, U32 owner, float life, float angle, float angleVar,
                             float turn, float turnVar, float in, float out, float size0, float size1, float size2,
                             float hold2, float out2, float alpha0, float alpha1, float alpha2)
{
    F(F32, o, 0x48) = life;
    F(F32, o, 0x8c) = alpha0;
    F(U16, o, 0x44) = (U16)id;
    F(U32, o, 0x98) = owner;
    F(S32, o, 0x4c) = 0;
    F(F32, o, 0x74) = life - (out + in);
    F(F32, o, 0x78) = size0;
    F(F32, o, 0x7c) = (size1 - size0) / in;
    F(F32, o, 0x70) = life - in;
    for (int i = 0; i < 16; i++) F(F32, o, i * 4) = (i % 5 == 0) ? 1.0f : 0.0f;
    F(F32, o, 0x94) = 0.0f;
    F(F32, o, 0x80) = 0.0f;
    F(F32, o, 0x84) = 0.0f;
    F(F32, o, 0x88) = 0.0f;
    F(F32, o, 0x90) = 0.0f;
    F(Vec3f, o, 0x50) = *pos;
    F(F32, o, 0x5c) = 0.5f;
    F(F32, o, 0x64) = 0.5f;
    F(F32, o, 0x60) = 0.5f;
    F(F32, o, 0x68) = angle + fn_801CDFCC(&lbl_80405F88, -angleVar, angleVar);
    float t = turn + fn_801CDFCC(&lbl_80405F88, -turnVar, turnVar);
    F(F32, o, 0x6c) = t * lbl_80406F88;
    F(F32, o, 0x68) = F(F32, o, 0x68) * lbl_80406F88;
    return o;
}
