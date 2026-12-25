#include "port/types.h"
#include "math/vec.h"
struct Rider { S32 obj; F32 mass; };
struct Riders { Rider r[3]; };
struct Sprung {                          // spring-mounted platform
    char p0[0x34];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel, spin;
    char p7c[0x134 - 0x7c];
    S32 flags;
    char p138[0x27c - 0x138];
    Vec3f center, centerOff;
    char p294[0x418 - 0x294];
    Vec3f axis, anchor;
    Mtx33 frame;
    S32 empty;
    F32 mass, f45c;
    F32 ext, extVel, extAcc;             // spring extension along the axis
    Vec3f worldAnchor;
    Mtx33 worldFrame;
    Vec3f worldVel;
    char p4a8[0x4c0 - 0x4a8];
    Riders was, riders;
};
extern "C" {
extern char lbl_803D5340[];              // message hub
void fn_801CA6EC(void*, int, int, void*, void*);   // post a message (the third word is a value here)
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) {
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    Vec3f r;
    SetCross(r, a, b);
    return r;
}
// Reports the height of the sprung platform's attachment point (*height) and its vertical speed (*speed) with the
// spring's rate +0x468; the speed (truncated) is also posted as message 0x2013a.
extern "C" void fn_800A9624(Sprung* s, F32* height, F32* speed)
{
    *height = s->worldAnchor.y;
    Vec3f p = s->anchor + s->axis * s->ext;
    float y = Y((Cross(s->spin, p) + s->axis * s->extAcc) * s->rot + s->vel);
    *speed = y;
    fn_801CA6EC(lbl_803D5340, 0x2013a, (int)y, s, (char*)s + 0x194);
}
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_FEWVALS=3
