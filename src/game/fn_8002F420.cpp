#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern F32 lbl_80406F8C;   // radians -> degrees
int Camera__TryComputeHeadingBetweenXZPoints(void*, float, float, F32*);   // (from, x, z, out heading in degrees)
float acosf(float);     // acosf
}

// View cone: position, range, horizontal arc (degrees), facing yaw, vertical limit, best angle so far.
struct ViewCone {
    Vec3f pos;
    F32 pad0c;
    F32 range;
    F32 arc;
    F32 yaw;
    F32 pad1c;
    S32 track;
    F32 best;
    F32 pitch;
};
struct Object {
    char p0[0x34];
    Vec3f pos;
    const Vec3f& Pos() const { return pos; }
};

static inline float WrapPi(float a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Clamp1(float v) {
    if (v < -1.0f) v = -1.0f;
    if (v > 1.0f) v = 1.0f;
    return v;
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }

// Is the object inside the cone? On success c->best is updated with the (absolute) angle.
extern "C" int fn_8002F420(ViewCone* c, Object* o) {
    Vec3f d, u, w;
    d = o->Pos() - c->pos;
    if (LenSq(d) > c->range * c->range) return 0;
    PORT_TEMP0(F32, ang);
    Camera__TryComputeHeadingBetweenXZPoints(c, o->Pos().x, o->Pos().z, &ang);
    float y;
    if (!(c->arc < 0.0f)) y = WrapPi(c->yaw);
    else y = WrapPi(lbl_80406F88 * 180.0f + c->yaw);
    ang = WrapPi(ang * lbl_80406F88 - y) * lbl_80406F8C;
    if (__builtin_fabsf(ang) > __builtin_fabsf(c->arc * 0.5f)) return 0;
    if (c->pitch != 0.0f) {
        u = o->Pos() - c->pos;
        w = u;
        u.Normalize();
        SetY(w, 0.0f);
        w.Normalize();
        float dot = (u * w).Ref().Sum();
        dot = Clamp1(dot);
        if (__builtin_fabsf(acosf(dot)) > c->pitch * lbl_80406F88) return 0;
    }
    if (c->track == 0) {
        c->best = __builtin_fabsf(ang);
    } else {
        if (!(__builtin_fabsf(ang) < c->best)) return 0;
        c->best = __builtin_fabsf(ang);
    }
    return 1;
}
