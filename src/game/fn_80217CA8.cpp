#include "port/types.h"
struct V3 { F32 x, y, z; };
struct P { char pad[0x14]; F32 f14; char pad2[0x74 - 0x18]; S32 f74; char pad3[0x94 - 0x78]; S32 f94; };
struct O { char pad[0x10]; S32 f10; };
extern "C" {
extern F32 lbl_80406F68;
extern const F32 lbl_8037F250[];
extern const F32 lbl_8037F254[];
extern const F32 lbl_8037F258[];
extern const F32 lbl_8037F25C[];
extern const F32 lbl_8037F260[];
extern const F32 lbl_8037F264[];
V3 fn_8023BE98(int, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
V3 fn_8023BF5C(int, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
float fn_8018CF54(float);
float fn_8018D04C(float);
P* fn_8029AC10(int);
P* fn_8029AC60(P*, int);
void fn_8021428C(V3*, V3*, V3*, F32*);
}
extern "C" void fn_80217CA8(O* o, F32* out)
{
    if (o->f10 == 0) {
        out[0] = lbl_8037F250[0];
        out[15] = lbl_8037F250[0];
        out[14] = lbl_8037F254[0];
        out[1] = lbl_8037F254[0];
        out[2] = lbl_8037F254[0];
        out[3] = lbl_8037F254[0];
        out[4] = lbl_8037F254[0];
        out[5] = lbl_8037F250[0];
        out[6] = lbl_8037F254[0];
        out[7] = lbl_8037F254[0];
        out[8] = lbl_8037F254[0];
        out[9] = lbl_8037F254[0];
        out[10] = lbl_8037F250[0];
        out[11] = lbl_8037F254[0];
        out[12] = lbl_8037F254[0];
        out[13] = lbl_8037F254[0];
    } else {
        V3 a;
        V3 b;
        V3 up;
        V3 d;
        V3 sq;
        a = fn_8023BE98(o->f10, 1);
        b = fn_8023BF5C(o->f10, 1);
        d.x = a.x - b.x;
        d.y = a.y - b.y;
        d.z = a.z - b.z;
        sq.x = d.x * d.x;
        sq.y = d.y * d.y;
        sq.z = d.z * d.z;
        float len = fn_8018CF54(sq.x + sq.y + sq.z);
        float ang = fn_8018D04C(lbl_8037F25C[0] / (len * lbl_8037F258[0]));
        float f = (ang + ang) * lbl_8037F260[0] * (lbl_8037F264[0] / (lbl_80406F68 + lbl_80406F68));
        P* p = fn_8029AC10(0);
        while (p) {
            if (p->f14 != f) {
                p->f74 = 1;
                p->f14 = f;
                p->f94 = 1;
            }
            p = fn_8029AC60(p, 0);
        }
        up.x = lbl_8037F254[0];
        up.y = lbl_8037F250[0];
        up.z = lbl_8037F254[0];
        fn_8021428C(&b, &a, &up, out);
    }
}
