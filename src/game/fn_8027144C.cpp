// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "math/vec.h"
struct Plane { Vec3f n; F32 d; };
struct Box { Vec3f min, max; const Vec3f& Min() const { return min; } const Vec3f& Max() const { return max; } };
struct Frustum {
    char pad0[0x80];
    Plane planes[7];        // +0x80
    char padF0[0x1cc - 0xf0];
    U8 skipNear;            // +0x1cc
    char pad1cd[3];
    S32 extra;              // +0x1d0: planes[6] is used
};
struct Stats { char pad[0x374]; S32 rejected; };
extern "C" {
extern Vec3f lbl_803D60DC[8];       // the corners of the tested box
extern GP(Stats) lbl_803D6A44[];
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline void SetX(Vec3f& v, float k) { v.x = k; }
static inline void SetY(Vec3f& v, float k) { v.y = k; }
static inline void SetZ(Vec3f& v, float k) { v.z = k; }
// i = 8 when all 8 corners are in front of the plane.
#define ALL_FRONT(pl) \
    for (i = 0; i < 8; i++) \
        if (Dot(lbl_803D60DC[i], pl.n) + pl.d <= 0.0f) break;
// r bit 1: some corner in front, bit 2: some corner behind; stops once both were seen.
#define SIDES(pl, code, next) \
{ \
    int r = 0; \
    for (i = 0; i < 8;) { \
        if (!(Dot(lbl_803D60DC[i], pl.n) + pl.d <= 0.0f)) r |= 1; \
        else r |= 2; \
        i++; \
        if (r == 3) break; \
    } \
    if (r == 1) goto reject; \
    if (r == 3) { *out = code; goto next; } \
}
// Frustum test of the box b against the planes of f. With `out`, the first plane the box straddles is
// stored in *out (0 when it is inside all of them) and only the later planes are still tested for rejection.
// Returns 0 when the box is outside, else 1.
extern "C" int fn_8027144C(Frustum* f, Box* b, U8* out)
{
    int i;
    lbl_803D60DC[0] = b->min;
    lbl_803D60DC[1] = b->min;
    SetZ(lbl_803D60DC[1], b->Max().z);
    lbl_803D60DC[2] = b->min;
    SetY(lbl_803D60DC[2], b->Max().y);
    lbl_803D60DC[3] = b->max;
    SetX(lbl_803D60DC[3], b->Min().x);
    lbl_803D60DC[4] = b->min;
    SetX(lbl_803D60DC[4], b->Max().x);
    lbl_803D60DC[5] = b->max;
    SetY(lbl_803D60DC[5], b->Min().y);
    lbl_803D60DC[6] = b->max;
    SetZ(lbl_803D60DC[6], b->Min().z);
    lbl_803D60DC[7] = b->max;
    if (f->extra) {
        ALL_FRONT(f->planes[6])
        if (i == 8) goto reject;
    }
    if (out) {
        if (!f->skipNear) {
            SIDES(f->planes[1], 2, test1)
        }
        SIDES(f->planes[0], 1, test2)
        SIDES(f->planes[2], 3, test3)
        SIDES(f->planes[3], 4, test4)
        SIDES(f->planes[4], 5, test5)
        SIDES(f->planes[5], 6, accept)
        *out = 0;
        return 1;
    }
    if (!f->skipNear) {
        ALL_FRONT(f->planes[1])
        if (i == 8) goto reject;
    }
test1:
    ALL_FRONT(f->planes[0])
    if (i == 8) goto reject;
test2:
    ALL_FRONT(f->planes[2])
    if (i == 8) goto reject;
test3:
    ALL_FRONT(f->planes[3])
    if (i == 8) goto reject;
test4:
    ALL_FRONT(f->planes[4])
    if (i == 8) goto reject;
test5:
    ALL_FRONT(f->planes[5])
    if (i == 8) {
reject:
        Stats* s = lbl_803D6A44[0];
        if (s) s->rejected++;
        return 0;
    }
accept:
    return 1;
}
