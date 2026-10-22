#include "port/types.h"
struct V3 { F32 x, y, z; };
struct P2 { F32 a, b; };
extern "C" {
extern const F32 lbl_8038A3CC[];
extern const F32 lbl_8038A3D0[];
extern const F32 lbl_8038A3D4[];
extern const F32 lbl_8038A3D8[];
void* memset(void*, int, unsigned int);
int fn_8029F2E4(int, int, int, int, V3*, P2*, S32*, int);
void fn_8029F92C(unsigned h);   // takes the previous call's result, left in r3 (protoscan LEFTOVER, 2026-10-07)
}
struct O { char pad[0x34]; S32 h; };
extern "C" void fn_802F372C(O* o, int a)
{
    int buf[4];
    V3 q[4];
    P2 uv[4];
    float c[2];
    float d[2];
    memset(buf, 0, 0x10);
    float k1 = lbl_8038A3CC[0];
    float k2 = lbl_8038A3D0[0];
    q[0].x = k1;
    q[0].z = k1;
    q[0].y = k1;
    q[1].x = k2;
    q[1].z = k1;
    q[1].y = k1;
    q[2].x = k2;
    q[2].z = k1;
    q[2].y = k2;
    q[3].x = k1;
    q[3].z = k1;
    q[3].y = k2;
    c[0] = lbl_8038A3D4[0];
    c[1] = lbl_8038A3D4[0];
    d[0] = lbl_8038A3D8[0];
    d[1] = lbl_8038A3D8[0];
    uv[0].b = c[1] - d[1];
    uv[0].a = c[0] - d[0];
    uv[1].a = c[0] + d[0];
    uv[1].b = c[1] - d[1];
    uv[2].a = c[0] + d[0];
    uv[2].b = c[1] + d[1];
    uv[3].a = c[0] - d[0];
    uv[3].b = c[1] + d[1];
    o->h = fn_8029F2E4(a, 0x46, 0x8000, 0x120, q, uv, buf, -1);
    fn_8029F92C(o->h);
}
