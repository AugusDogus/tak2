#include "port/types.h"
#include "math/vec.h"
struct Crumb { S32 used; Vec3f pos; S32 serial; };   // breadcrumb for the follow camera
extern "C" Crumb lbl_803C60B0[];                     // ring of 40
struct Follower { char pad0[0x198]; S32 cursor; S32 serial; };   // cursor -1: empty
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Drops a breadcrumb for the follower at p: the first one goes to record 0; later ones are only added once p is
// at least 0.25 away from the previous record, and the cursor wraps after 40 records.
extern "C" void fn_800F7288(Follower* o, Vec3f* p)
{
    if (o->cursor == -1) {
        lbl_803C60B0[0].pos = *p;
        lbl_803C60B0[0].used = 1;
        lbl_803C60B0[0].serial = o->serial;
        o->cursor = 1;
        o->serial++;
        return;
    }
    int prev = o->cursor - 1;
    if (prev < 0) prev = 39;
    Vec3f d = *p;
    d = d - lbl_803C60B0[prev].pos;
    if (LenSq(d) < 0.0625f) return;
    lbl_803C60B0[o->cursor].pos = *p;
    lbl_803C60B0[o->cursor].used = 1;
    lbl_803C60B0[o->cursor].serial = o->serial;
    o->serial++;
    o->cursor = (o->cursor + 1) % 40;
}
