// The view volume of a view: building it, moving it to world space, and the culling tests of spheres and boxes against it.
#define OWNS_8026F704
#include "game/functions.h"
#include "game/camera.h"

extern "C" {
extern const F32 lbl_80406F70;      // pi / 2
extern Vec3f lbl_803D60DC[8];       // the corners that are worked on
void AABB__SetEmpty(Aabb* box);
void AABB__AddPoints(Aabb* box, const Vec3f* p, int n);
int AABB__Intersect(const Aabb* a, const Aabb* b, Aabb* common);
int AABB__OverlapsSphereBounds(const Aabb* box, const Sphere* s);
void Frustum__SetFog(Frustum* f, int fogOn, float fogStart, float fogEnd);
}

// Indices of Frustum::local and Frustum::world.
enum {
    kPlaneNear,
    kPlaneFar,
    kPlaneTop,
    kPlaneBottom,
    kPlaneRight,
    kPlaneLeft,
    kPlaneFogEnd,
    kPlaneFogStart
};

// Called by gfxInitVideo.
extern "C" void fn_802706B0() {}

static inline void MirrorX(Vec3f& v, const Vec3f& o) { v.Set(-o.x, 0.0f, o.z); }
static inline void MirrorY(Vec3f& v, const Vec3f& o) { v.Set(0.0f, -o.y, o.z); }

// The rectangle at depth z with the half size (x, y).
static inline void SetRectangle(Vec3f* v, float x, float y, float z)
{
    v[0].Set(x, y, z);
    v[1].Set(-v[0].x, v[0].y, v[0].z);
    v[2].Set(-v[0].x, -v[0].y, v[0].z);
    v[3].Set(v[0].x, -v[0].y, v[0].z);
}

// Sets up the volume in camera space, looking along -z. fov is the vertical field of view in degrees.
extern "C" void Frustum__Setup(Frustum* f, float nearClip, float farClip, int fogOn, float fogStart, float fogEnd, float fov,
                            float aspect)
{
    float halfY = fov * 0.5f;
    float angle = lbl_80406F70;
    halfY *= lbl_80406F88;
    float tilt = angle - halfY;
    f->local[kPlaneNear].n.Set(0.0f, 0.0f, 1.0f);
    f->local[kPlaneNear].d = nearClip;
    f->local[kPlaneFar].n.Set(0.0f, 0.0f, -1.0f);
    f->local[kPlaneFar].d = -farClip;
    f->local[kPlaneTop].n.Set(0.0f, sinf(tilt), cosf(tilt));
    f->local[kPlaneTop].d = 0.0f;
    MirrorY(f->local[kPlaneBottom].n, f->local[kPlaneTop].n);
    f->local[kPlaneBottom].d = 0.0f;
    float halfX = atanf(tanf(halfY) * aspect);
    angle -= halfX;
    f->local[kPlaneRight].n.Set(sinf(angle), 0.0f, cosf(angle));
    f->local[kPlaneRight].d = 0.0f;
    MirrorX(f->local[kPlaneLeft].n, f->local[kPlaneRight].n);
    f->local[kPlaneLeft].d = 0.0f;
    Frustum__SetFog(f, fogOn, fogStart, fogEnd);
    float slopeY = tanf(halfY);
    float slopeX = tanf(halfX);
    float z = -nearClip;
    SetRectangle(&f->corners[0], slopeX * z, slopeY * z, z);
    int last = kPlaneFar;
    if (f->fogCulls) last = kPlaneFogEnd;
    float d = f->local[last].d;
    SetRectangle(&f->corners[4], slopeX * d, slopeY * d, d);
    SetRectangle(f->skyCorners, slopeX * -10000.0f, slopeY * -10000.0f, -10000.0f);
}

// Sets the fog planes. Fog that ends before the far plane hides what is behind its end.
extern "C" void Frustum__SetFog(Frustum* f, int fogOn, float fogStart, float fogEnd)
{
    if (fogOn) {
        if (fogEnd < -f->local[kPlaneFar].d) {
            f->local[kPlaneFogEnd].n.Set(0.0f, 0.0f, -1.0f);
            f->local[kPlaneFogEnd].d = -fogEnd;
            f->fogCulls = 1;
        } else {
            f->fogCulls = 0;
        }
        f->local[kPlaneFogStart].n.Set(0.0f, 0.0f, 1.0f);
        f->local[kPlaneFogStart].d = fogStart;
        f->fogOn = 1;
    } else {
        f->fogCulls = 0;
        f->fogOn = 0;
    }
}

// Rotates a direction; the result goes to r and is returned as well.
static inline Vec3f RotateTo(Vec3f& r, const Vec3f& v, const Mtx44& m)
{
    r.Set(v.x * m.m[0][0] + v.y * m.m[1][0] + v.z * m.m[2][0],
          v.x * m.m[0][1] + v.y * m.m[1][1] + v.z * m.m[2][1],
          v.x * m.m[0][2] + v.y * m.m[1][2] + v.z * m.m[2][2]);
    return r;
}

// Moves the planes and corners to world space and rebuilds the bounds.
extern "C" void Frustum__TransformToWorld(Frustum* f, const Mtx44* cameraToWorld)
{
    Vec3f p;
    for (int i = 0; i < 8; i++) {
        RotateTo(f->world[i].n, f->local[i].n, *cameraToWorld);
        p = f->local[i].n * -f->local[i].d;
        p = cameraToWorld->Transform(p);
        f->world[i].d = (-(f->world[i].n * p)).Sum();
    }
    for (int i = 0; i < 8; i++) lbl_803D60DC[i] = cameraToWorld->Transform(f->corners[i]);
    AABB__SetEmpty(&f->bounds);
    AABB__AddPoints(&f->bounds, lbl_803D60DC, 8);
    // The bounds for the sky: the near rectangle and the one at the depth of the sky.
    for (int i = 0; i < 4; i++) lbl_803D60DC[4 + i] = cameraToWorld->Transform(f->skyCorners[i]);
    AABB__SetEmpty(&f->skyBounds);
    AABB__AddPoints(&f->skyBounds, lbl_803D60DC, 8);
}

// Distance of a point from a world plane, positive outside. As a macro, because Plane::Dist loads the members in another order.
#define DISTANCE(plane, p) (Dot(p, f->world[plane].n) + f->world[plane].d)

static inline int RejectSphere()
{
    Scene* scene = lbl_803D6A44[0];
    if (scene) scene->stats.culledSpheres++;
    return 0;
}

// Outside a plane: rejected. Across it: the plane is stored and the rest is only tested for rejection, from `next` on.
#define FIND_CROSSED(plane, next) \
    d = DISTANCE(plane, s->center); \
    if (d > r) return RejectSphere(); \
    if (d > minusR) { \
        if (d > 0.0f) centerInside = 0; \
        *crossed = plane + 1; \
        goto next; \
    }
#define TEST_PLANE(plane) \
    d = DISTANCE(plane, s->center); \
    if (d > r) return RejectSphere(); \
    if (d > 0.0f) centerInside = 0;

// Sphere against the volume: 0 outside, 1 its centre is inside, 2 only a part of it is inside. When given, `crossed` receives
// 1 + the first plane that cuts the sphere, 0 for none. The last parameter is not used.
extern "C" int Frustum__TestSphere(Frustum* f, const Sphere* s, U8* crossed, int)
{
    float r = s->radius;
    float minusR = -r;
    float d;
    if (f->testFog) {
        if (DISTANCE(kPlaneFogEnd, s->center) > r) return RejectSphere();
    }
    int centerInside = 1;
    if (crossed) {
        if (!f->testSky) {
            FIND_CROSSED(kPlaneFar, testNear)
        }
        FIND_CROSSED(kPlaneNear, testTop)
        FIND_CROSSED(kPlaneTop, testBottom)
        FIND_CROSSED(kPlaneBottom, testRight)
        FIND_CROSSED(kPlaneRight, testLeft)
        FIND_CROSSED(kPlaneLeft, done)
        *crossed = 0;
        return 1;
    }
    if (!f->testSky) {
        TEST_PLANE(kPlaneFar)
    }
testNear:
    TEST_PLANE(kPlaneNear)
testTop:
    TEST_PLANE(kPlaneTop)
testBottom:
    TEST_PLANE(kPlaneBottom)
testRight:
    TEST_PLANE(kPlaneRight)
testLeft:
    TEST_PLANE(kPlaneLeft)
done:
    return centerInside ? 1 : 2;
}

// Leaves the loop with i = 8 when all corners are outside the plane.
#define COUNT_OUTSIDE(plane) \
    for (i = 0; i < 8; i++) \
        if (DISTANCE(plane, lbl_803D60DC[i]) <= 0.0f) break;
// Bit 1 of `sides`: a corner is outside, bit 2: a corner is inside. With both, the plane is stored and the rest is only
// tested for rejection, from `next` on.
#define FIND_STRADDLED(plane, next) \
    { \
        int sides = 0; \
        for (i = 0; i < 8;) { \
            if (DISTANCE(plane, lbl_803D60DC[i]) > 0.0f) sides |= 1; \
            else sides |= 2; \
            i++; \
            if (sides == 3) break; \
        } \
        if (sides == 1) goto reject; \
        if (sides == 3) { \
            *crossed = plane + 1; \
            goto next; \
        } \
    }

// Box against the volume: 0 when it is outside one of the planes, else 1. When given, `crossed` receives 1 + the first plane
// that cuts the box, 0 for none.
extern "C" int Frustum__TestAABB(Frustum* f, const Aabb* box, U8* crossed)
{
    int i;
    lbl_803D60DC[0] = box->lo;
    lbl_803D60DC[1] = box->lo;
    SetZ(lbl_803D60DC[1], box->Hi().z);
    lbl_803D60DC[2] = box->lo;
    SetY(lbl_803D60DC[2], box->Hi().y);
    lbl_803D60DC[3] = box->hi;
    SetX(lbl_803D60DC[3], box->Lo().x);
    lbl_803D60DC[4] = box->lo;
    SetX(lbl_803D60DC[4], box->Hi().x);
    lbl_803D60DC[5] = box->hi;
    SetY(lbl_803D60DC[5], box->Lo().y);
    lbl_803D60DC[6] = box->hi;
    SetZ(lbl_803D60DC[6], box->Lo().z);
    lbl_803D60DC[7] = box->hi;
    if (f->testFog) {
        COUNT_OUTSIDE(kPlaneFogEnd)
        if (i == 8) goto reject;
    }
    if (crossed) {
        if (!f->testSky) {
            FIND_STRADDLED(kPlaneFar, testNear)
        }
        FIND_STRADDLED(kPlaneNear, testTop)
        FIND_STRADDLED(kPlaneTop, testBottom)
        FIND_STRADDLED(kPlaneBottom, testRight)
        FIND_STRADDLED(kPlaneRight, testLeft)
        FIND_STRADDLED(kPlaneLeft, accept)
        *crossed = 0;
        return 1;
    }
    if (!f->testSky) {
        COUNT_OUTSIDE(kPlaneFar)
        if (i == 8) goto reject;
    }
testNear:
    COUNT_OUTSIDE(kPlaneNear)
    if (i == 8) goto reject;
testTop:
    COUNT_OUTSIDE(kPlaneTop)
    if (i == 8) goto reject;
testBottom:
    COUNT_OUTSIDE(kPlaneBottom)
    if (i == 8) goto reject;
testRight:
    COUNT_OUTSIDE(kPlaneRight)
    if (i == 8) goto reject;
testLeft:
    COUNT_OUTSIDE(kPlaneLeft)
    if (i == 8) {
reject:
        Scene* scene = lbl_803D6A44[0];
        if (scene) scene->stats.culledBoxes++;
        return 0;
    }
accept:
    return 1;
}

// Chooses what the next tests use: for the sky the far plane and the fog do not count.
static inline void SelectBounds(int sky)
{
    if (sky) {
        lbl_80406068->testSky = 1;
        lbl_80406068->testFog = 0;
        lbl_80406068->testBounds = &lbl_80406068->skyBounds;
    } else {
        lbl_80406068->testSky = sky;
        lbl_80406068->testBounds = &lbl_80406068->bounds;
        lbl_80406068->testFog = lbl_80406068->fogCulls;
    }
}

// The tests below use the current frustum (Frustum__SetCurrent) and return 0 for what is outside.
extern "C" int Frustum__TestAABBCurrent(const Aabb* box, int sky)
{
    SelectBounds(sky);
    int visible;
    if (AABB__Intersect(lbl_80406068->testBounds, box, 0)) visible = Frustum__TestAABB(lbl_80406068, box, 0);
    else visible = 0;
    return visible;
}

extern "C" int Frustum__TestSphereCurrent(const Sphere* s, int sky)
{
    SelectBounds(sky);
    int overlaps = AABB__OverlapsSphereBounds(lbl_80406068->testBounds, s);
    int visible = 0;
    if (overlaps != 0) {
        int result = Frustum__TestSphere(lbl_80406068, s, 0, 0);
        visible = 1;
        if (result == 0) visible = 0;
    }
    return visible;
}

extern "C" int Frustum__IsSphereVisible(const Sphere* s, int sky) { return Frustum__TestSphereCurrent(s, sky); }

extern "C" int Frustum__IsAABBVisible(const Aabb* box, int sky) { return Frustum__TestAABBCurrent(box, sky); }

extern "C" void Frustum__SetCurrent(Frustum* f);

// The same with a given frustum, which becomes the current one.
extern "C" int Frustum__TestSphereIn(Frustum* f, const Sphere* s, int sky)
{
    Frustum__SetCurrent(f);
    return Frustum__IsSphereVisible(s, sky);
}

extern "C" int Frustum__TestAABBIn(Frustum* f, const Aabb* box, int sky)
{
    Frustum__SetCurrent(f);
    return Frustum__IsAABBVisible(box, sky);
}

// For an object with both: the planes are tested with the box only when the centre of the sphere is outside. `crossed` is just
// cleared, and `unused` goes to a parameter that is not read.
extern "C" int Frustum__TestSphereAndAABBCurrent(const Sphere* s, const Aabb* box, U8* crossed, int unused, int sky)
{
    SelectBounds(sky);
    if (AABB__Intersect(lbl_80406068->testBounds, box, 0) == 0) return 0;
    if (crossed) *crossed = 0;
    int result = Frustum__TestSphere(lbl_80406068, s, 0, unused);
    if (result == 0) return 0;
    int visible = 1;
    if (result != 1) visible = Frustum__TestAABB(lbl_80406068, box, 0);
    return visible;
}

// Sets the current frustum.
extern "C" void Frustum__SetCurrent(Frustum* f) { lbl_80406068 = f; }

extern "C" int Frustum__IsSphereAndAABBVisible(const Sphere* s, const Aabb* box, U8* crossed, int unused, int sky)
{
    return Frustum__TestSphereAndAABBCurrent(s, box, crossed, unused, sky);
}
