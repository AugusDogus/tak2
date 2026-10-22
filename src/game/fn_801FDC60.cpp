#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=1,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=0,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=1,0x92000088=0,0x9200002c=0x00000000,0x9200009c=0,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=1,0x9200002c=0xbf800000,0x9200009c=1,0x92000038=0x3f800000,0x9200003c=0x00000000,0x92000040=0x3f800000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=1,0x9200002c=0x3f800000,0x9200009c=0,0x92000038=0x3f000000,0x9200003c=0x00000000,0x92000040=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0x00000000,0x9200003c=0x3f800000,0x92000040=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0x40000000,0x9200003c=0x00000000,0x92000040=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000080=0,0x9200008c=0,0x92000088=0,0x9200002c=0x00000000,0x9200009c=1,0x92000038=0xc0000000,0x9200003c=0x00000000,0x92000040=0x00000000
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern const F32 lbl_8037D0C8[], lbl_8037D0CC[], lbl_8037D0D0[];
extern F32 lbl_80406F68[1];
void fn_8020F138(Vec4f* out);   // out pointer like its definition (was declared returning by value; host ABI, 2026-10-07)
void fn_8020D3A0(F32*, Vec3f*, int, int, int);  // out a1=9
void fn_8020F814(F32*, F32*);
void fn_8020F15C(F32*);
float fn_8018C24C(float, float);
}
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
extern "C" void fn_801FDC60(char* o)
{
    if (F(int, o, 0x80) || F(int, o, 0x8c)) {
        Vec4f t;
        fn_8020F138(&t);
        Vec4f q = t;
        F(Vec4f, o, 0x50) = q;
        F(float, o, 0x60) = lbl_8037D0C8[0];
        return;
    }
    Vec3f v = F(Vec3f, o, 0x38);
    if (F(int, o, 0x88) && F(float, o, 0x2c) < lbl_8037D0C8[0]) {
        Vec3f n = Neg(v);
        v = n;
    }
    if (F(int, o, 0x9c) == 0) {
        Vec3f n = Neg(v);
        v = n;
    }
    float m[9];
    fn_8020D3A0(m, &v, 2, 1, 1);
    float z = lbl_8037D0C8[0];
    float M4[16];
    M4[0] = m[0]; M4[1] = m[1]; M4[2] = m[2]; M4[3] = z;
    M4[4] = m[3]; M4[5] = m[4]; M4[6] = m[5]; M4[7] = z;
    M4[8] = m[6]; M4[9] = m[7]; M4[10] = m[8]; M4[11] = z;
    M4[12] = z; M4[13] = z; M4[14] = z; M4[15] = lbl_8037D0CC[0];
    float q[4];
    fn_8020F814(M4, q);
    fn_8020F15C(q);
    F(float, o, 0x50) = q[0];
    F(float, o, 0x54) = q[1];
    F(float, o, 0x58) = q[2];
    F(float, o, 0x5c) = q[3];
    float yaw;
    if (v.z != z)
        yaw = fn_8018C24C(v.x, v.z);
    else if (v.x == z)
        yaw = z;
    else if (v.x > z)
        yaw = lbl_80406F68[0] * lbl_8037D0D0[0];
    else
        yaw = -lbl_80406F68[0] * lbl_8037D0D0[0];
    F(float, o, 0x60) = yaw;
}
