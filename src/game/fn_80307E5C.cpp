// ppcdiff-run: --sane PPC_ARGS=a2=0
// ppcdiff-run: --sane PPC_ARGS=a2=2
// ppcdiff-run: --sane PPC_ARGS=a2=5
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a2=4
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_8040638C;
extern F32 lbl_80405968;
extern F32 lbl_80404870[];               // texture v offset per strip pair
void fn_802C0C7C(void*);                 // lock a dynamic mesh
void fn_802C0E3C(void*);                 // unlock it
}
// Writes one edge (vertices idx and idx + 1) of a water strip into the dynamic mesh of the strip set (o; mesh
// handle +0x48: stride +0x24, data +0x2c, colour offset +0x38, texture offset +0x44): both vertices get the colour
// +0x70 and the positions p0 / p1; the texture coordinates are (1, v) and (0, 1) with
// v = t * lbl_8040638C * lbl_80405968 + table[idx / 2].
extern "C" void fn_80307E5C(char* o, int idx, Vec3f* p0, Vec3f* p1, float t)
{
    fn_802C0C7C(o + 0x48);
    char* m = F(GP(char), o, 0x48);
    F(U32, F(GP(char), m, 0x2c), idx * F(S32, m, 0x24) + F(S32, m, 0x38)) = F(U32, o, 0x70);
    m = F(GP(char), o, 0x48);
    F(U32, F(GP(char), m, 0x2c), (idx + 1) * F(S32, m, 0x24) + F(S32, m, 0x38)) = F(U32, o, 0x70);
    m = F(GP(char), o, 0x48);
    F(Vec3f, F(GP(char), m, 0x2c), idx * F(S32, m, 0x24)) = *p0;
    m = F(GP(char), o, 0x48);
    F(Vec3f, F(GP(char), m, 0x2c), (idx + 1) * F(S32, m, 0x24)) = *p1;
    float v = t * lbl_8040638C * lbl_80405968 + lbl_80404870[idx >> 1];
    m = F(GP(char), o, 0x48);
    char* uv = F(GP(char), m, 0x2c) + idx * F(S32, m, 0x24) + F(S32, m, 0x44);
    F(F32, uv, 0) = 1.0f;
    F(F32, uv, 4) = v;
    m = F(GP(char), o, 0x48);
    uv = F(GP(char), m, 0x2c) + (idx + 1) * F(S32, m, 0x24) + F(S32, m, 0x44);
    F(F32, uv, 0) = 0.0f;
    F(F32, uv, 4) = 1.0f;
    fn_802C0E3C(o + 0x48);
}
