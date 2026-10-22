#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" {
extern const F32 lbl_8038A2F8[];
extern const F32 lbl_8038A2FC[];
extern const F32 lbl_8038A300[];
extern const F32 lbl_8038A304[];
float fn_8020CAB0(void);
float fn_8018CF54(float);
float fn_802F149C(V3*, int, float, float, float, float); // out a1=3
void fn_802F12E4(V3*, V3*, char*);
}
extern "C" void fn_802F0490(V3* c, float rad, float h, char* o, int a)
{
    V3 p;
    V3 u;
    V3 t;
    V3 d;
    V3 n;
    float K = lbl_8038A2F8[0];
    do {
        float x = fn_8020CAB0();
        float y = fn_8020CAB0();
        u.x = x;
        u.y = y;
    } while (u.x * u.x + u.y * u.y > K);
    p.x = u.x * rad + c->x;
    p.z = u.y * rad + c->z;
    float g = fn_802F149C(&t, a, p.x, p.z, c->y, lbl_8038A2FC[0]);
    K = lbl_8038A2F8[0];
    p.y = (K - (u.x * u.x + u.y * u.y)) * (rad * lbl_8038A300[0]) + (g + h);
    float r1 = fn_8020CAB0();
    float r2 = fn_8020CAB0();
    d.x = r1;
    d.z = r2;
    d.y = lbl_8038A304[0];
    V3 sq(d.x * d.x, d.y * d.y, d.z * d.z);
    float k = K / fn_8018CF54(sq.x + sq.y + sq.z);
    n = V3(d.x * k, d.y * k, d.z * k);
    fn_802F12E4(&t, &n, o);
    *(V3*)(o + 0x30) = p;
}
