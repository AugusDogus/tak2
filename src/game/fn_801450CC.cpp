// ppcdiff-run: PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_FEWVALS=3
// ppcdiff-sweep: args=a9 PPC_RET=fn_8011515C=0
// ppcdiff-run: PPC_RET=fn_8011515C=0
// ppcdiff-run: PPC_RET=fn_8011515C=1
// ppcdiff-run: PPC_RET=fn_8011515C=3
// ppcdiff-run: PPC_RET=fn_8011515C=4
// ppcdiff-run: PPC_RET=fn_8011515C=2
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
extern const F32 lbl_80406F68;   // pi
extern const F32 lbl_80406F8C;   // 180 / pi
extern char lbl_803631C8[];
int fn_8011515C(void*, const char*, int);
float fn_8018CF54(float);          // sqrtf
float fn_8018C24C(float, float);   // atan2f
float fn_8018D424(float);
float fn_8018D25C(float);
}
static inline unsigned Exp(float f) { return (*(unsigned*)&f >> 23) & 0xff; }
static inline bool Tiny(float a, float b)
{
    unsigned e = Exp(a);
    if (e == 0)
        return true;
    return Exp(b) >= e + 0x7f;
}
// path follower: classify the position on the spline (0..6) from the end distances, slope and facing
extern "C" int fn_801450CC(char* s)
{
    if (PORT_F(S32, s, 0xec) == 0)
        return 6;
    int k = fn_8011515C(PORT_F(char*, s, 0), lbl_803631C8, 0);
    int idx = PORT_F(S16, s, 0x64);
    char* pts = PORT_F(char*, PORT_F(char*, s, 0x7c), 0x418);
    char* p0 = pts + 0x28;
    char* pi_ = pts + idx * 0x34 + 0x28;
    float ax = PORT_F(F32, p0, 0) - PORT_F(F32, pi_, 0);
    float ay = PORT_F(F32, p0, 4) - PORT_F(F32, pi_, 4);
    float az = PORT_F(F32, p0, 8) - PORT_F(F32, pi_, 8);
    float h = fn_8018CF54(ax * ax + az * az);
    float ang;
    if (ay == 0.0f) {
        if (h == 0.0f)
            ang = 0.0f;
        else if (OLe(h, 0.0f))
            ang = -lbl_80406F68 * 0.5f;
        else
            ang = lbl_80406F68 * 0.5f;
    } else
        ang = fn_8018C24C(h, ay);
    char* p = PORT_F(char*, s, 0x7c) + 0x40c;
    float slope = ang * lbl_80406F8C;
    char* arr = PORT_F(char*, p, 0xc);
    char* pl = arr + (PORT_F(S32, p, 8) - 1) * 0x34 + 0x28;
    float bx = PORT_F(F32, arr, 0x28) - PORT_F(F32, pl, 0);
    float by = PORT_F(F32, arr, 0x2c) - PORT_F(F32, pl, 4);
    float bz = PORT_F(F32, arr, 0x30) - PORT_F(F32, pl, 8);
    float da = ax * ax + ay * ay + az * az;
    float db = bx * bx + by * by + bz * bz;
    float dx = fn_8018D424(PORT_F(F32, PORT_F(char*, s, 0), 0x36c));
    float dz = fn_8018D25C(PORT_F(F32, PORT_F(char*, s, 0), 0x36c));
    float dy = 0.0f;
    idx = PORT_F(S16, s, 0x64);
    p = PORT_F(char*, s, 0x7c) + 0x40c;
    float len = PORT_F(F32, p, 0x6c);
    float tx, ty, tz;
    if (Tiny(len, 1.0f)) {
        char* e = PORT_F(char*, p, 0x3c) + idx * 0x6c + 0x24;
        tx = PORT_F(F32, e, 0);
        ty = PORT_F(F32, e, 4);
        tz = PORT_F(F32, e, 8);
    } else {
        float inv = 1.0f / len;
        char* a = PORT_F(char*, p, 0x3c) + idx * 0x6c + 0x18;
        char* b = PORT_F(char*, p, 0xc) + idx * 0x34 + 0x28;
        tx = (PORT_F(F32, b, 0) - PORT_F(F32, a, 0)) * inv;
        ty = (PORT_F(F32, b, 4) - PORT_F(F32, a, 4)) * inv;
        tz = (PORT_F(F32, b, 8) - PORT_F(F32, a, 8)) * inv;
    }
    float dot = dx * tx + dy * ty + dz * tz;
    float flat = fn_8018CF54(tx * tx + tz * tz);
    if (!OGe(da, db * 0.6f) && k != 1 && k != 3)
        return OLe(dot, 0.0f) ? 4 : 0;
    if (!OLe(slope, 30.0f) && !OGe(flat, 1.0f))
        return k == 1 ? 2 : 5;
    if (k == 0 || k == 4)
        return OLe(dot, 0.0f) ? 4 : 0;
    return OLe(dot, 0.0f) ? 3 : 1;
}
