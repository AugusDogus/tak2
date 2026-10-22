#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct V4 { F32 x, y, z, w; };
struct Color { unsigned char r, g, b, a; };
extern "C" {
extern V4 lbl_803A92F0;
extern F32 lbl_80384958[];
extern F32 lbl_8038495C[];
extern F32 lbl_80384960[];
void fn_803218B4(int, Color*);   // in a2=1
}
extern "C" void fn_802BA708(Vec3f* v)
{
    lbl_803A92F0.x = v->x;
    lbl_803A92F0.y = v->y;
    lbl_803A92F0.z = v->z;
    lbl_803A92F0.w = lbl_80384958[0];
    float k = lbl_8038495C[0];
    float x = v->x * k;
    float y = v->y * k;
    float z = v->z * k;
    v->x = x;
    v->y = y;
    v->z = z;
    float one = lbl_80384958[0];
    float a = one;
    if (v->x < one) a = v->x;
    float b = one;
    if (v->y < one) b = v->y;
    float c = one;
    if (v->z < one) c = v->z;
    Color col;
    col.r = (int)(a * lbl_80384960[0]);
    col.g = (int)(b * lbl_80384960[0]);
    col.b = (int)(c * lbl_80384960[0]);
    col.a = 0xff;
    Color d = col;
    fn_803218B4(4, &d);
}
