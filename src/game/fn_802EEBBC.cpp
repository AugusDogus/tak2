#include "port/types.h"
#include "game/vtab.h"
struct V3 { F32 x, y, z; };
struct W { char pad[0x14]; VS3(a) virtual float S3(V3*); };
struct Body { char pad[0x34]; V3 p34; V3 p40; char pad2[0xc]; V3 p58; V3 p64; };
struct Ent { GP(Body) b; char pad[0x14]; F32 len2; F32 f1c; V3 v1; V3 v2; F32 mn; GP(W) w; F32 mx; };
struct Obj { char pad[0x14]; Ent e[1]; };
extern "C" {
extern const F32 lbl_8038A298[];
extern const F32 lbl_8038A29C[];
float fn_8018CF54(float);
}
extern "C" void fn_802EEBBC(char* o)
{
    int n = *(S32*)(o + 0x234);
    for (int i = 0; i < n; i++) {
        Ent* e = (Ent*)(o + 0x14) + i;
        Body* b = e->b;
        V3 t;
        t.x = b->p64.x * b->p64.x;
        t.y = b->p64.y * b->p64.y;
        t.z = b->p64.z * b->p64.z;
        e->len2 = t.x + t.y + t.z;
        e->v1 = b->p58;
        e->v2 = b->p40;
        float d = fn_8018CF54(e->len2 * e->f1c);
        float m = lbl_8038A298[0];
        if (!(d >= m))
            m = d;
        e->mn = m;
        if (e->w) {
            V3 c = e->b->p34;
            float r = e->w->S3(&c);
            float x = lbl_8038A29C[0];
            if (r > x)
                x = r;
            e->mx = x;
        }
    }
}
