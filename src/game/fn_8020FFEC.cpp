#include "port/types.h"
struct V3 { F32 x, y, z; };
extern "C" {
extern const F32 lbl_8037EDCC[];
float fn_8018D424(float);
float fn_8018D25C(float);
}
extern "C" void fn_8020FFEC(float ang, V3* out, V3* a, V3* b)
{
    float s = fn_8018D424(ang);
    float c = fn_8018D25C(ang);
    float k = lbl_8037EDCC[0] - c;
    V3 P;
    P.x = a->x * c;
    P.y = a->y * c;
    P.z = a->z * c;
    V3 Q;
    Q.x = b->x * k;
    Q.y = b->y * k;
    Q.z = b->z * k;
    V3 t;
    t.x = b->x * a->x;
    t.y = b->y * a->y;
    t.z = b->z * a->z;
    float dot = t.x + t.y + t.z;
    V3 R;
    R.x = Q.x * dot;
    R.y = Q.y * dot;
    R.z = Q.z * dot;
    V3 S;
    S.x = P.x + R.x;
    S.y = P.y + R.y;
    S.z = P.z + R.z;
    V3 C;
    C.x = b->y * a->z - a->y * b->z;
    C.y = a->x * b->z - b->x * a->z;
    C.z = b->x * a->y - a->x * b->y;
    V3 D;
    D.x = C.x * s;
    D.y = C.y * s;
    D.z = C.z * s;
    out->x = S.x + D.x;
    out->y = S.y + D.y;
    out->z = S.z + D.z;
}
