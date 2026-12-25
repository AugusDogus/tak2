#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
// Followed object: slot 10 gives its focus point.
struct TargetBase {
    char p0[0x30];
    VS8(a) VS2(b) virtual Vec3f* Focus();
};
struct Target : TargetBase {
    Vec3f pos;
};
struct Camera {
    char p0[0xc];
    VS5(a) virtual void Reset(int);
};
struct BanjoCamera : Camera {
    GP(Target) target;
    char p14[0x2c - 0x14];
    Vec3f eye;
    Vec3f from;
    Vec3f lastFocus;
    Vec3f look;
    S32 resets;
    char p60[0x78 - 0x60];
    S32 fixed;
    S32 f7c;
    F32 easeLeft;
    Vec3f easeFrom, easeLook;
};
extern "C" {
extern F32 lbl_803D5278[];               // frame time
extern F32 lbl_80405710, lbl_8040571C;   // view extents
extern Vec3f lbl_803D6148;               // up
Vec3f fn_80211FB8(BanjoCamera* c, Vec3f* move);
Vec3f fn_80212554(BanjoCamera* c, Vec3f* eye, Vec3f* look);
void fn_8021428C(Vec3f* eye, Vec3f* look, Vec3f* up, void* out);
}
// By value like the += and *= of math/vec.h.
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
// Per-frame follow update: tracks the target, pulls the camera back inside the allowed distance and eases the eye and look
// points over the remaining time.
extern "C" void fn_80211AAC(BanjoCamera* c, void* out)
{
    if (c->fixed) {
        fn_8021428C(&c->from, &c->look, &lbl_803D6148, out);
        return;
    }
    float dt = lbl_803D5278[0];
    if (c->resets > 0) {
        c->Reset(0);
        c->resets = 0;
    }
    Vec3f move, look;
    move = *c->target->Focus() - c->lastFocus;
    look = fn_80211FB8(c, &move);
    c->eye = fn_80212554(c, &c->eye, &look);
    float dist = (c->eye - c->target->pos).Length();
    if (!(dist <= fn_8018CF54(lbl_80405710 * lbl_80405710 + lbl_8040571C * lbl_8040571C) * 1.5f)) c->Reset(0);
    if (!(c->easeLeft <= 0.0f)) {
        float k = dt / c->easeLeft;
        if (!(k <= 1.0f)) k = 1.0f;
        Vec3f a = c->from;
        a -= c->easeFrom;
        a *= k;
        a += c->easeFrom;
        Vec3f b = look;
        b -= c->easeLook;
        b *= k;
        b += c->easeLook;
        fn_8021428C(&a, &b, &lbl_803D6148, out);
        c->easeLeft -= dt;
        c->easeFrom = a;
        c->easeLook = b;
    } else {
        fn_8021428C(&c->from, &look, &lbl_803D6148, out);
    }
    c->lastFocus = *c->target->Focus();
    c->look = look;
}
