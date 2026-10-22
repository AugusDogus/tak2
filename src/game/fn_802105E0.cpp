#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
extern "C" {
extern const F32 lbl_8037EF0C[];
extern const F32 lbl_8037EF10[];
extern const F32 lbl_8037EF14[];
float fn_8018CF54(float);
}
extern "C" void fn_802105E0(V3* o)
{
    float a = lbl_8037EF0C[0];
    float b = lbl_8037EF10[0];
    float c = lbl_8037EF14[0];
    o[0].x = a; o[0].y = b; o[0].z = a;
    o[1].x = a; o[1].y = c; o[1].z = a;
    o[2].x = b; o[2].y = a; o[2].z = a;
    o[3].x = c; o[3].y = a; o[3].z = a;
    o[4].x = b; o[4].y = b; o[4].z = b;
    o[5].x = c; o[5].y = b; o[5].z = b;
    o[6].x = b; o[6].y = c; o[6].z = b;
    o[7].x = c; o[7].y = c; o[7].z = b;
    o[8].x = a; o[8].y = b; o[8].z = a;
    o[9].x = c; o[9].y = a; o[9].z = a;
    o[10].x = a; o[10].y = c; o[10].z = a;
    o[11].x = c; o[11].y = a; o[11].z = a;
    V3* p = o;
    do {
        V3 sq(p->x * p->x, p->y * p->y, p->z * p->z);
        float k = b / fn_8018CF54(sq.x + sq.y + sq.z);
        V3 n(p->x * k, p->y * k, p->z * k);
        *p = n;
        p++;
    } while (p <= o + 11);
}
