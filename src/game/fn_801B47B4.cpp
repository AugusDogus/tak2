#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Mat3 {
    F32 m[9];
    Mat3& operator=(const Mat3& o) {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2];
        m[3] = o.m[3]; m[4] = o.m[4]; m[5] = o.m[5];
        m[6] = o.m[6]; m[7] = o.m[7]; m[8] = o.m[8];
        return *this;
    }
};
struct Pair {
    Vec3f a, b;
    Pair& operator=(const Pair& o) { a = o.a; b = o.b; return *this; }
};
struct Bone {
    S32 id;
    Pair ab;
    F32 f;
    char pad20[8];
    Mat3 rot;
    Vec3f c;
    Bone& operator=(const Bone& o) {
        ab = o.ab;
        f = o.f;
        rot = o.rot;
        c = o.c;
        return *this;
    }
};
struct Elem { GP(void) vt; Bone bone; void Set(const Bone& b) { bone = b; } };
struct Pose { GP(void) vt; S32 kind; GP(Elem) elems; U32 count; S32 v10, v14; };
extern "C" {
void CollisionVolumeSet__Destroy(Pose*, int);            // destructor
Pose* fn_802C3650(void*, int, int);      // constructor
}
// vptr at +0 (base with only virtuals), pose at +4
struct SkelBase { VS8(a) VS6(b) virtual int Kind(); };
struct Skel : SkelBase { GP(Pose) pose; };
// Replace the pose by a copy of n bones (none when src is 0).
extern "C" int fn_801B47B4(Skel* s, const Bone* src, int n)
{
    if (s->pose) CollisionVolumeSet__Destroy(s->pose, 3);
    if (!src) {
        s->pose = 0;
        return 1;
    }
    int kind = s->Kind();
    s->pose = fn_802C3650(operator new(sizeof(Pose)), kind, n);
    Pose* p = s->pose;
    if (!p) return 0;
    p->count = n;
    for (unsigned i = 0; i < p->count; i++) p->elems[i].Set(src[i]);
    return 1;
}
