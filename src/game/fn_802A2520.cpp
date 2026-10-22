#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) : x(a), y(b), z(c) {}
};
struct O { char pad[0x18]; GP(V3) base; char pad1[0x30 - 0x1c]; F32 t; char pad2[0x38 - 0x34]; S32 n; GP(GP(void)) objs; GP(V3) a; GP(V3) b; };
extern "C" {
extern F32 lbl_80406F68;
extern F32 lbl_80406F6C;
extern const F32 lbl_80384080[];
extern const F32 lbl_80384084[];
extern const F32 lbl_80384088[];
extern const F32 lbl_8038408C[];
float fn_8018D25C(float);
float fn_8018D424(float);
void fn_802A4C90(void*);
}
extern "C" int fn_802A2520(O* o, float dt)
{
    o->t = o->t + dt;
    float a = o->t * lbl_80384080[0];
    if (a > lbl_80384084[0] || !(a >= lbl_80384088[0]))
        a = lbl_8038408C[0];
    while (a < -lbl_80406F68)
        a += lbl_80406F6C;
    while (a > lbl_80406F68)
        a -= lbl_80406F6C;
    float c = fn_8018D25C(a);
    float s = fn_8018D424(a);
    float h = lbl_80384080[0];
    float s2 = s + s;
    V3* b = o->base;
    float sh = s * h;
    float ch = c * h;
    V3* p = o->a;
    p[0] = V3(b->x + sh, b->y, b->z + ch);
    float c2 = c + c;
    V3* q = o->b;
    q[0] = V3(b->x + s2, b->y, b->z + c2);
    b = o->base;
    p = o->a;
    p[1] = V3(b->x, b->y + sh, b->z + ch);
    b = o->base;
    q = o->b;
    q[1] = V3(b->x, b->y + s2, b->z + c2);
    b = o->base;
    p = o->a;
    p[2] = V3(b->x + sh, b->y + ch, b->z);
    b = o->base;
    q = o->b;
    q[2] = V3(b->x + s2, b->y + c2, b->z);
    int i = 0;
    if (i < o->n) {
        int off = 0;
        do {
            i++;
            fn_802A4C90(*(GP(void)*)((char*)o->objs + off));
            off += 4;
        } while (i < o->n);
    }
    return 1;
}
