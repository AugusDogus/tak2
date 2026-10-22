#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern S32 lbl_80406020;
extern Vec3f lbl_803D5780;               // result vector
extern F32 lbl_803D5FF8[16];           // view matrix
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
float fn_8018CF54(float);                // sqrtf
}

// Camera/offset anchor: returns (in lbl_803D5780) the point at distance c[0x84] from c+0x10 in the
// direction given by angle c[0x8c], interpreted by the mode in the top two bits of c->0xc->0x54:
// 0 = in the view plane (rows 0/1 of the view matrix), 1 = on the ground plane (x/z), 2 = around the
// axis c+0x1c (basis built from it), 3 = unchanged.
extern "C" Vec3f* fn_802926DC(char* c) {
    if (lbl_80406020 == 0) lbl_80406020 = 1;
    float a = F(float, c, 0x8c);
    float s = fn_8018D424(a);
    float co = fn_8018D25C(a);
    float r = F(float, c, 0x84);
    Vec3f p = F(Vec3f, c, 0x10);
    unsigned mode = F(unsigned, F(char*, c, 0xc), 0x54) & 0xc0000000u;
    switch (mode) {
    case 0x40000000u:
        lbl_803D5780.x = r * s + p.x;
        lbl_803D5780.z = r * co + p.z;
        lbl_803D5780.y = p.y;
        break;
    case 0x80000000u: {
        Vec3f v = F(Vec3f, c, 0x1c);
        if (v.x == 0.0f && v.y == 0.0f && v.z == 0.0f) goto plane;
        lbl_803D5780.y = 0.0f;
        lbl_803D5780.z = r * -co;
        lbl_803D5780.x = r * s;
        Vec3f n = v * (1.0f / fn_8018CF54(v.x * v.x + v.y * v.y + v.z * v.z));
        if (n.y < -0.99f) {
            lbl_803D5780.y = 0.0f;
            lbl_803D5780.z = r * co;
            lbl_803D5780.x = r * -s;
        } else if (n.y < 0.99f) {
            Vec3f b(0.0f - n.x * n.y, 1.0f - n.y * n.y, 0.0f - n.z * n.y);
            b = b * (1.0f / fn_8018CF54(b.x * b.x + b.y * b.y + b.z * b.z));
            Vec3f k(b.y * n.z - n.y * b.z, n.x * b.z - b.x * n.z, b.x * n.y - n.x * b.y);
            Vec3f o = lbl_803D5780;
            lbl_803D5780 = Vec3f(o.x * b.x + o.y * n.x + o.z * k.x, o.x * b.y + o.y * n.y + o.z * k.y, o.x * b.z + o.y * n.z + o.z * k.z);
        }
        lbl_803D5780 = lbl_803D5780 + p;
        break;
    }
    case 0: {
    plane:
        float rs = r * s;
        float rc = r * co;
        F32* M = lbl_803D5FF8;
        lbl_803D5780 = Vec3f(rc * M[0] + rs * M[4], rc * M[1] + rs * M[5], rc * M[2] + rs * M[6]);
        lbl_803D5780 = lbl_803D5780 + p;
        break;
    }
    }
    return &lbl_803D5780;
}
