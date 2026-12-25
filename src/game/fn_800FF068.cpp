// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=0 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x2,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x0,0x92615bdc=1
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=0
// ppcdiff-run: PPC_VRET=0x92600000 PPC_ARGS=a1=0x92500000,a2=0x92580000,a3=0x92590000 PPC_RET=fn_800F647C=1 PPC_POKE=a1+0x10=0x92610000,a1+0x14=0x04000002,0x92615bdc=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct TargetBase {
    char p0[0x30];
    VS8(a) VS2(b)
    virtual Vec3f* Focus();              // slot 10
};
struct Target : TargetBase {
    char p34[0x36c - 0x34];
    F32 yaw;
    char p370[0x5bdc - 0x370];
    S32 low;
};
struct FollowCam {
    char p0[0x10];
    GP(Target) target;
    U32 flags;
    char p18[0x30 - 0x18];
    char hints[0x104 - 0x30];
    F32 height;
    char p108[0x144 - 0x108];
    F32 defDist;
    char p148[4];
    F32 focusY;
};
extern "C" {
extern F32 lbl_80406F8C;                 // 180 / pi
int fn_800F647C(void*, float x, float z, F32* ang);            // out a2=1
int fn_800FCD7C(FollowCam*, Vec3f*, Vec3f*, int, float);       // in a2=3 a3=3 out a3=3
void fn_801B74A0(float, float, Vec3f*, Vec3f*);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f& AddYr(Vec3f& v, float d) { v.y += d; return v; }
static inline float AddYf(Vec3f& v, float d) { v.y += d; return v.y; }
static inline float AddYg(Vec3f& v, float d) { float y = v.y + d; v.y = y; return y; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void AddY(Vec3f& v, float d) { v.y += d; }
extern "C" void fn_800FF068(FollowCam* c, Vec3f* eye, Vec3f* look)
{
    Vec3f pos;
    pos = *c->target->Focus();
    AddY(pos, c->focusY);
    float y = Y(pos);
    float deg = c->target->yaw * lbl_80406F8C;
    float h;
    if (c->target->low) h = y + 0.25f; else h = y + c->height;
    look->y = h;
    Vec3f& P = pos;
    float dist = __builtin_fabsf(c->defDist * 0.7f);
    F32 hint;
    c->flags &= ~0x04000000;
#define TRY(a, d) fn_801B74A0(a, d, eye, look); fn_800FCD7C(c, &P, look, 2, 0.0f); if (!(c->flags & 2)) return;
    if (fn_800F647C(c->hints, pos.x, P.z, &hint) == 1) {
        TRY(hint, -dist)
        TRY(hint, -dist * 0.7f)
        TRY(hint, -dist * 0.5f)
    }
    TRY(deg, -dist)
    TRY(deg, -dist * 0.7f)
    TRY(deg, -dist * 0.5f)
    TRY(deg + 45.0f, -dist)
    TRY(deg - 45.0f, -dist)
    TRY(deg, dist)
    TRY(deg + 90.0f, dist)
    TRY(deg - 90.0f, dist)
    TRY(deg + 45.0f, dist)
    TRY(deg - 45.0f, dist)
    fn_801B74A0(hint, -0.5f, eye, look);
    c->flags &= ~2;
}
