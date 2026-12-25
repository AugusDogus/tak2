#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0,0x92600000=0x280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30280,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x10000,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x0,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x20200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0,0x92600000=0x10200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x40200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x10200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260010c,0x92600000=0x10280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x10000,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x10200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x10200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x20200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x10000,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x10000,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x40200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x10000,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x20000,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x20280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x20200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x70200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x20200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x20200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x10000,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x20000,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x20200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x70200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x20280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x30200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x30280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x30200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x50200,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x30200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0,0x92600000=0x30200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x40200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x30200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x30200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x70200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x30200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x40200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x50200,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x40200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x40000,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x60200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x40280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x40280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x40000,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x40200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x40200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x50280,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x40200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x50000,0x92600084=0x92600100,0x926000fc=0x0,0x9260000c=0x92810000,0x92600100=0x50200,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x50280,0x92600284=0,0x926002fc=0x0,0x9260020c=0x92810000
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x50200,0x92600084=0x92600100,0x926000fc=0x0,0x9260000c=0x92810000,0x92600100=0x30200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x50200,0x92600284=0,0x926002fc=0x0,0x9260020c=0x92810000
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x50200,0x92600084=0x92600100,0x926000fc=0x0,0x9260000c=0x92810000,0x92600100=0x0,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x50200,0x92600284=0,0x926002fc=0x0,0x9260020c=0x92810000
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260010c,0x92600000=0x50200,0x92600084=0x92600100,0x926000fc=0x0,0x9260000c=0x92810000,0x92600100=0x80200,0x92600184=0x92600200,0x92600154=0x92800000,0x92600200=0x50200,0x92600284=0,0x926002fc=0x0,0x9260020c=0x92810000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x60200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x10280,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x60200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x60280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x60200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0,0x92600000=0x60280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x60200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x60280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0,0x92600000=0x60200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x60200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0,0x92600000=0x70280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x80200,0x92600184=0x92600200,0x92600154=0x92800000,0x92600200=0x70200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x70000,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x50200,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x70000,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260000c,0x92600000=0x70280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x60200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x70280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x70200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x30280,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x70200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x80200,0x92600084=0x92600100,0x92600054=0x92800000,0x92600100=0x60200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x80280,0x92600284=0,0x92600254=0x92800000
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x80200,0x92600084=0x92600100,0x92600054=0x92800000,0x92600100=0x70200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x80280,0x92600284=0,0x92600254=0x92800000
// ppcdiff-run: PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x80200,0x92600084=0x92600100,0x92600054=0x92800000,0x92600100=0x20200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x80280,0x92600284=0,0x92600254=0x92800000
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x80200,0x92600084=0x92600100,0x92600054=0x92800000,0x92600100=0x70200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x80200,0x92600284=0,0x92600254=0x92800000
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x90200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x20200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x90280,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260010c,0x92600000=0x90200,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x60200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x90200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1 PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=0,0x803D6EE0=0x9260010c,0x92600000=0x90280,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x50200,0x92600184=0x92600200,0x926001fc=0x0,0x9260010c=0x92810000,0x92600200=0x90200,0x92600284=0,0x926002fc=0x0
// ppcdiff-run:  PPC_POKE=0x803D6EB8=0x92600000,0x803D6ED8=0x92700000,0x80405818=1,0x803D6EE0=0x9260000c,0x92600000=0x90000,0x92600084=0x92600100,0x926000fc=0x0,0x92600100=0x200,0x92600184=0x92600200,0x926001fc=0x0,0x92600200=0x90000,0x92600284=0,0x926002fc=0x0
// ppcdiff-run: PPC_POKE=0x803D6EB8=0
struct M4;
extern "C" {
extern const F32 lbl_80406F88;     // pi / 180
int fn_8000FBA0(M4*, const M4*);
float fn_8018D424(float);          // sinf
float fn_8018D25C(float);          // cosf
}
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f(const Vec3f& o, int) { Set(o.x, o.y, o.z); }
    Vec3f Get() const { return Vec3f(x, y, z); }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
};
struct M4 {
    F32 m[4][4];
    M4() {}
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
    // rotation by Euler angles in degrees: Z * (X * Y)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x * lbl_80406F88);
        y.SetRotY(a.y * lbl_80406F88);
        z.SetRotZ(a.z * lbl_80406F88);
        t.Mul(x, y);
        Mul(z, t);
    }
};
struct Pose { char pad[0xc]; M4 m; };
struct Effect { U8 pad0; U8 type; U16 flags; char pad4[0x80]; GP(Effect) next; };
struct Pulse {                     // colour that oscillates and fades
    Vec3f color; char padc[0x1c];
    F32 phase, speed;              // +0x28
    char pad30[8];
    F32 level, rate, time;         // +0x38
    U8 flags;                      // +0x44
};
struct Effect0 { char pad[0xc]; Vec3f pos, world, vel, acc, dir, worldDir; F32 time; U8 flags; };
struct Effect1 { char pad[0xc]; Pulse pulse; };
struct Effect2 {
    char pad[0xc]; Vec3f pos, world;
    F32 radius, pad28, rate, accel, level, levelRate, time;   // +0x24
    U8 flags;                      // +0x40
};
struct Effect3 {
    char pad[0xc]; Vec3f pos, vel, acc, amp, offset; char pad48[0x18];
    F32 radius, pad64, onTime, on, offTime, off, time;        // +0x60
    U8 flags;                      // +0x7c
};
struct Effect5 { char pad[0xc]; GP(Vec3f) pos; char pad10[0x18]; F32 radius, pad2c, time; };
struct Effect7 { char pad[0xc]; Vec3f pos, world, vel, acc; char pad3c[0x10]; F32 time; U8 flags; };
struct Effect8 {
    char pad[0xc]; Vec3f pos, world, vel, acc, angles; char pad48[8];
    F32 time; GP(Pose) localPose; GP(Pose) pose; U8 flags;   // +0x50
};
struct Mgr {
    char pad0[0xc]; GP(Effect) head; char pad10[0x1c];
    GP(GP(Effect)) work; S32 count; GP(Pulse) current;       // +0x2c
};
struct Clock { F32 dt; S32 pad[3]; };
extern "C" {
extern Mgr lbl_803D6EAC;
extern Clock lbl_803D5278;
extern S32 lbl_80405818;           // debug draw on
extern char lbl_80405F88;          // random generator
void fn_801BDB9C(const Vec3f*, int, float);
float fn_801CDFCC(char*, float, float);
void fn_80288F18(Pulse*);
void fn_8028A8A4(Effect*);
}
// Advances every active effect by the frame time and removes the finished ones.
extern "C" void fn_8028901C(void)
{
    if (!lbl_803D6EAC.head) return;
    float dt = lbl_803D5278.dt;
    lbl_803D6EAC.count = 0;
    Effect* n = lbl_803D6EAC.head;
    while (n) {
        Effect* cur = n;
        n = n->next;
        if (cur->flags & 0x200) {
            lbl_803D6EAC.work[lbl_803D6EAC.count++] = cur;
            cur->flags |= 0x80;
        }
    }
    for (int i = 0; i < lbl_803D6EAC.count; i++) {
        Effect* e = lbl_803D6EAC.work[i];
        if (!(e->flags & 0x80)) continue;
        int done = 0;
        switch (e->type) {
        case 0: {
            Effect0* p = (Effect0*)e;
            if (p->flags & 2) p->pos = p->pos.Get() + p->vel.Get() * dt;
            if (p->flags & 4) p->vel = p->vel.Get() + p->acc.Get() * dt;
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case 1: {
            Effect1* p = (Effect1*)e;
            if (p->pulse.flags & 1) p->pulse.phase += p->pulse.speed * dt;
            if (p->pulse.flags & 2) {
                p->pulse.level += p->pulse.rate * dt;
                if (p->pulse.level <= 0.0f) done = 1;
            }
            if (p->pulse.time != 0.0f) {
                p->pulse.time -= dt;
                if (p->pulse.time <= 0.0f) {
                    p->pulse.time = 0.0f;
                    if ((p->pulse.flags & 4) && p->pulse.rate != 0.0f) p->pulse.flags |= 2;
                    else done = 1;
                }
            }
            if (done && lbl_803D6EAC.current == &p->pulse) lbl_803D6EAC.current = 0;
            else lbl_803D6EAC.current = &p->pulse;
            fn_80288F18(&p->pulse);
            break;
        }
        case 2: {
            Effect2* p = (Effect2*)e;
            p->radius += p->rate * dt;
            if (p->radius <= 0.0f) done = 1;
            if (p->accel != 0.0f) {
                p->rate += p->accel * dt;
                if (!(p->rate >= 0.0f)) {
                    p->rate = 0.0f;
                    p->accel = 0.0f;
                    if (p->levelRate <= 0.0f) p->levelRate = 0.1f;
                }
            }
            if (p->flags & 2) {
                p->level += p->levelRate * dt;
                if (p->level <= 0.0f) done = 1;
            }
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    if ((p->flags & 4) && p->levelRate != 0.0f) p->flags |= 2;
                    else done = 1;
                }
            }
            break;
        }
        case 3: {
            Effect3* p = (Effect3*)e;
            if (p->flags & 1) p->pos = p->pos.Get() + p->vel.Get() * dt;
            if (p->flags & 2) p->vel = p->vel.Get() + p->acc.Get() * dt;
            if (lbl_80405818) { PORT_TEMP(Vec3f, c)(p->pos, 0); fn_801BDB9C(&c, 6, p->radius); }
            if (p->on != 0.0f) {
                p->on -= dt;
                if (p->on <= 0.0f) {
                    p->on = 0.0f;
                    float k = fn_801CDFCC(&lbl_80405F88, 0.75f, 1.25f);
                    p->offset = p->amp.Get() * k;
                    p->off = p->offTime * fn_801CDFCC(&lbl_80405F88, 0.75f, 1.25f);
                }
            } else if (p->off != 0.0f) {
                p->off -= dt;
                if (p->off <= 0.0f) {
                    p->off = 0.0f;
                    p->on = p->onTime * fn_801CDFCC(&lbl_80405F88, 0.75f, 1.25f);
                }
            }
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) done = 1;
            }
            break;
        }
        case 4:
            break;
        case 5: {
            Effect5* p = (Effect5*)e;
            if (lbl_80405818) fn_801BDB9C(p->pos, 6, p->radius);
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case 6: {
            Effect2* p = (Effect2*)e;
            p->radius += p->rate * dt;
            if (p->accel != 0.0f) {
                p->rate += p->accel * dt;
                if (!(p->rate >= 0.0f)) {
                    p->rate = 0.0f;
                    p->accel = 0.0f;
                    if (p->levelRate <= 0.0f) p->levelRate = 0.1f;
                }
            }
            if (p->flags & 8) {
                if (p->flags & 0x20) p->level = -p->level;
                p->level += p->levelRate * dt;
                if (p->level <= 0.0f) done = 1;
                if (p->flags & 0x20) p->level = -p->level;
            }
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    if ((p->flags & 0x10) && p->levelRate != 0.0f) p->flags |= 8;
                    else done = 1;
                }
            }
            break;
        }
        case 7: {
            Effect7* p = (Effect7*)e;
            if (p->flags & 1) p->pos = p->pos.Get() + p->vel.Get() * dt;
            if (p->flags & 2) p->vel = p->vel.Get() + p->acc.Get() * dt;
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    done = 1;
                }
            }
            break;
        }
        case 8: {
            Effect8* p = (Effect8*)e;
            if (p->flags & 1) p->pos = p->pos.Get() + p->vel.Get() * dt;
            if (p->flags & 2) p->vel = p->vel.Get() + p->acc.Get() * dt;
            if (p->time != 0.0f) {
                p->time -= dt;
                if (p->time <= 0.0f) {
                    p->time = 0.0f;
                    done = 1;
                }
            }
            Vec3f c(p->angles, 0);
            p->localPose->m.SetEuler(c);
            break;
        }
        }
        if (done) fn_8028A8A4(e);
    }
}
