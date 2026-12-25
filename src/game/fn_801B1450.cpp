#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern Vec3f lbl_803D3C40;
extern F32 lbl_804055D0;
}
struct Part { U8 pad00[0x28]; GP(Vec3f) pos; U8 pad2c[0x30]; };
struct PartList { U8 pad00[8]; GP(Part) items; U32 count; };
struct PartRef {
    U8 pad00[4];
    GP(PartList) list;
    S32 valid;
    PartList* Get() { return valid ? list : 0; }
};
struct Body {
    U8 pad000[0x34];
    Vec3f pos;     // 0x34
    U8 pad040[0x150];
    PartRef parts; // 0x190
    F32 mass;      // 0x19c
    U8 pad1a0[0x7c];
    Vec3f center;  // 0x21c
    U8 pad228[0x84];
    Vec3f anchor;  // 0x2ac
    U8 pad2b8[0x88];
    F32 energy;    // 0x340
};
// Translate the body and everything attached to it by d, and update its potential energy (-m * k * g.d).
extern "C" int fn_801B1450(Body* p, const Vec3f& d)
{
    p->center += d;
    p->pos += d;
    p->anchor += d;
    PartList* l = p->parts.Get();
    if (l) {
        for (unsigned i = 0; i < l->count; i++)
            *l->items[i].pos += d;
    }
    p->energy += -p->mass * lbl_804055D0 * (d * lbl_803D3C40).Ref().Sum();
    return 1;
}
