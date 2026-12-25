#include "port/types.h"
#include "math/vec.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct Combo { char pad0[0x14]; S32 kind; };
struct Hold { S32 combo; F32 time; };
struct Trail {
    S32 mode, m4;
    char pad8[0x54];
    GP(Combo) cur;                       // +0x5c
    char pad60[0x104];
    GP(Hold) holds;                      // +0x164
};
struct Result { U32 flags; S32 trick; S32 score; F32 bounce; S32 r; };
extern "C" {
extern F32 lbl_80406F88;                 // degrees to radians
extern Vec3f lbl_803C6490;               // last contact: tangent
extern Vec3f lbl_803C649C;               // last contact: surface normal
extern Vec3f lbl_803C64A8;               // last contact: point
extern S32 lbl_80405194;                 // last contact was ground
extern U32 lbl_80405184, lbl_80405188, lbl_80405190;   // result flags
Hold* fn_801785D4(Trail*);
void fn_8017854C(Trail*, float, char*);
void fn_801783F4(Trail*, float, char*, int);
int fn_801797C4(Trail*, int, int, Result*);
void fn_80177E48(Trail*, int, float);
void fn_80177F34(Trail*, float, int);
void fn_80177C6C(Trail*, char*);
float cosf(float);                // cos
}
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b)
{
    r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a));
}
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
// Ends the current combo at a contact and records the contact (tangent = up projected off the axis `axis`, normal,
// point) in globals. Ground (normal within 90 degrees of the axis and not forced off by `wall`) -> the score of the
// combos from fn_801797C4 (flag lbl_80405190 when positive); wall -> flags lbl_80405184 | lbl_80405188, trick 0x1006
// and the bounce factor -2 * (normal . axis - 1).
extern "C" void fn_801791CC(Trail* s, float dt, Result* out, char* pad, Vec3f* pos, Vec3f* nrm, Vec3f* at, Vec3f* axis, int wall)
{
    memset(out, 0, sizeof(Result));
    if (s->cur) {
        if (s->cur->kind == 5 && s->m4) return;
        int done = 0;
        if (s->cur->kind == 5) {
            Hold* h = fn_801785D4(s);
            if (!h || h->time == 0.0f) {
                fn_8017854C(s, dt, pad);
                done = 1;
            }
        }
        if (!done) fn_801783F4(s, dt, pad, 1);
    }
    Vec3f v;
    Vec3f up(0.0f, 1.0f, 0.0f);
    v = Cross(*axis, Cross(*axis, up));
    float l = v.Length();
    v *= 1.0f / l;
    lbl_803C6490 = v;
    lbl_803C649C = *nrm;
    lbl_803C64A8 = *at;
    int ground = (*nrm * *axis).Ref().Sum() >= cosf(lbl_80406F88 * 90.0f);
    if (wall) ground = 0;
    lbl_80405194 = ground;
    if (s->holds) out->score = fn_801797C4(s, ground, 1, out);
    if (ground) {
        if (out->score > 0) out->flags |= lbl_80405190;
    } else {
        out->score = 0;
        out->flags |= lbl_80405184;
        out->flags |= lbl_80405188;
        float d = (*nrm * *axis).Ref().Sum();
        out->trick = 0x1006;
        out->bounce = (d - 1.0f) * -2.0f;
    }
    fn_80177E48(s, 2, 0.0f);
    fn_80177F34(s, 0.0f, 2);
    fn_80177C6C(s, pad);
}
