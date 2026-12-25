#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x8,0x91410070=0x8
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x10,0x91410070=0x10
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x18,0x91410070=0x18
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x2,0x91410070=0x2
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0x0,0x91410070=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=0,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
// ppcdiff-run: PPC_FEWVALS=3 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
// ppcdiff-run: PPC_CMPVALS=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_RET=fn_802AF19C=1,fn_802AD9D8=0x1234 PPC_POKE=a1+8=2,a1+0xc=0x91400000,0x91400000=0x91420000,0x91400034=0x91420000,a1+0x3c=0x91410000,a1+0x44=0x40000000,a1+0x6c=0x3f800000,a1+0x78=1,a1+0x38=0,a1+0xf4=0,0x91410004=0xa,0x91410070=0xa
#include "math/vec.h"
struct M4;
extern "C" {
float fn_8018D424(float);  // sinf
float fn_8018D25C(float);  // cosf
int fn_8000FBA0(M4*, M4*);  // out a1=16 in a2=16
}
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        fn_8000FBA0(this, &t);
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    // rotation by Euler angles: Z * (X * Y)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, y);
        Mul(z, t);
    }
    void SetPos(const Vec3f& p) { m[3][0] = p.x; m[3][1] = p.y; m[3][2] = p.z; }
};
struct Model;
struct Node { char p0[0xd0]; GP(Model) model; };
struct Link { GP(Node) node; char p4[0x24]; Vec3f pos; };
struct State {
    S32 f0;
    S32 flags;            // 0x04
    char p8[0x18 - 8];
    Vec3f cur;            // 0x18
    Vec3f vel;            // 0x24
    Vec3f next;           // 0x30
    Vec3f goal;           // 0x3c
    char p48[0x6c - 0x48];
};
struct Clock { F32 dt; char rest[0x10]; };   // only dt is known here
extern "C" {
extern S32 lbl_80407058;   // state flag mask: simulated
extern S32 lbl_80407054;   // state flag mask: pinned
extern Clock lbl_803D5278;
int fn_802AF19C(Model*, unsigned char*, const char*);  // out a2=2
int fn_802AD9D8(Model*, int);
int fn_8020E6CC(M4*, M4*);  // out a2=16
void fn_80287EC4(Vec3f*, Vec3f*, int);
}
struct Chain {
    char p0[8];
    S32 count;            // 0x08
    GP(Link) links;       // 0x0c
    char p10[0x38 - 0x10];
    GP(Chain) nextChain;  // 0x38
    GP(State) states;     // 0x3c
    F32 rate;             // 0x40
    F32 f44;              // 0x44
    char p48[0x10];
    Vec3f wind;           // 0x58
    F32 windScale;        // 0x64
    S32 skeleton;         // 0x68, number of links that follow the skeleton
    F32 dt;               // 0x6c
    S32 f70;
    S32 f74;
    S32 f78;              // 0x78
    char bone[0x10];      // 0x7c, name of the bone that carries the collision box
    Vec3f offset;         // 0x8c
    Vec3f angles;         // 0x98
    S32 boneId;           // 0xa4
    M4 local;             // 0xa8
    char pe8[0xf4 - 0xe8];
    S32 active;           // 0xf4
    M4 world;             // 0xf8
    M4 inverse;           // 0x138
    int Fixed(int i) const {
        int f = states[i].flags;
        int r = 0;
        if (f & lbl_80407058) r = !(f & lbl_80407054);
        return r;
    }
};
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Start of a step of a dangling chain: velocities from the last step, the wind at the mean position of the links that
// feel it, the frame of the collision box, and the number of links that follow the skeleton.
extern "C" void fn_8024A03C(Chain* o)
{
    if (!IsZero(o->dt, o->f44)) {
        float inv = o->f44 / o->dt;
        for (int i = 0; i < o->count; i++) {
            o->states[i].vel = (o->links[i].pos - o->states[i].cur) * inv;
            o->states[i].cur = o->links[i].pos;
            o->states[i].goal = o->states[i].next;
        }
    }
    PORT_TEMP(Vec3f, pos)(0.0f, 0.0f, 0.0f);
    Vec3f vel(0.0f, 0.0f, 0.0f);
    int n = 0;
    o->active = 0;
    for (int i = 0; i < o->count; i++) {
        if (o->states[i].flags & 8) {
            n++;
            pos += o->states[i].cur;
            vel += o->states[i].vel;
        }
        int a = o->active;
        if (o->states[i].flags & 0x10) a |= 1;
        o->active = a != 0;
    }
    Zero(o->wind);
    o->windScale = 0.0f;
    if (n > 0) {
        float k = 1.0f / (float)n;
        pos *= k;
        vel *= k;
        fn_80287EC4(&pos, &o->wind, 0x10);
        if (!IsZero(lbl_803D5278.dt, 1.0f)) o->wind *= 1.0f / lbl_803D5278.dt;
        else Zero(o->wind);
        Vec3f d = o->wind - vel;
        o->windScale = d.Length();
    }
    if (o->active && o->f78) {
        PORT_TEMP0(unsigned char, id);
        if (fn_802AF19C(o->links[0].node->model, &id, o->bone)) {
            o->boneId = fn_802AD9D8(o->links[0].node->model, id);
            o->local.SetEuler(o->angles);
            o->local.SetPos(o->offset);
        } else {
            o->boneId = 0;
            o->world.SetEuler(o->angles);
            o->world.SetPos(o->offset);
            fn_8020E6CC(&o->world, &o->inverse);
        }
    }
    if (o->states[0].flags & 2) o->states[0].flags |= 1;
    o->skeleton = o->count - 1;
    while (o->skeleton > 0 && !o->Fixed(o->skeleton)) o->skeleton--;
    if (o->nextChain) fn_8024A03C(o->nextChain);
}
