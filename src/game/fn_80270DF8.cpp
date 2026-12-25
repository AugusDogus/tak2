#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a3=0
#include "math/vec.h"
struct Plane { Vec3f n; F32 d; };
struct Sphere { Vec3f c; F32 r; };
struct Frustum {
    Plane local[8];
    Plane world[8];
    char pad100[0x1cc - 0x100];
    U8 noFar;
    char pad1cd[3];
    S32 fog;
};
struct Stats { char pad[0x370]; S32 culled; };
extern "C" GP(Stats) lbl_803D6A44[];
inline int Reject()
{
    Stats* g = lbl_803D6A44[0];
    if (g) g->culled++;
    return 0;
}
// Signed distance of the sphere centre from world plane i.
#define DIST(i) ((s->c * o->world[i].n).Ref().Sum() + o->world[i].d)
// Sphere against the view volume: 0 outside, 1 inside, 2 crossing. cache receives 1 + the first crossed plane (0: none).
extern "C" int fn_80270DF8(Frustum* o, Sphere* s, U8* cache)
{
    float r = s->r;
    float nr = -r;
    float d;
    if (o->fog) {
        if (DIST(6) > r) return Reject();
    }
    int inside = 1;
    if (cache) {
        if (!o->noFar) {
            d = DIST(1);
            if (d > r) return Reject();
            if (!(d <= nr)) {
                if (!(d <= 0.0f)) inside = 0;
                *cache = 2;
                goto plane0;
            }
        }
        d = DIST(0);
        if (d > r) return Reject();
        if (!(d <= nr)) {
            if (!(d <= 0.0f)) inside = 0;
            *cache = 1;
            goto plane2;
        }
        d = DIST(2);
        if (d > r) return Reject();
        if (!(d <= nr)) {
            if (!(d <= 0.0f)) inside = 0;
            *cache = 3;
            goto plane3;
        }
        d = DIST(3);
        if (d > r) return Reject();
        if (!(d <= nr)) {
            if (!(d <= 0.0f)) inside = 0;
            *cache = 4;
            goto plane4;
        }
        d = DIST(4);
        if (d > r) return Reject();
        if (!(d <= nr)) {
            if (!(d <= 0.0f)) inside = 0;
            *cache = 5;
            goto plane5;
        }
        d = DIST(5);
        if (d > r) return Reject();
        if (!(d <= nr)) {
            if (!(d <= 0.0f)) inside = 0;
            *cache = 6;
            goto done;
        }
        *cache = 0;
        return 1;
    }
    if (!o->noFar) {
        d = DIST(1);
        if (d > r) return Reject();
        if (!(d <= 0.0f)) inside = 0;
    }
plane0:
    d = DIST(0);
    if (d > r) return Reject();
    if (!(d <= 0.0f)) inside = 0;
plane2:
    d = DIST(2);
    if (d > r) return Reject();
    if (!(d <= 0.0f)) inside = 0;
plane3:
    d = DIST(3);
    if (d > r) return Reject();
    if (!(d <= 0.0f)) inside = 0;
plane4:
    d = DIST(4);
    if (d > r) return Reject();
    if (!(d <= 0.0f)) inside = 0;
plane5:
    d = DIST(5);
    if (d > r) return Reject();
    if (!(d <= 0.0f)) inside = 0;
done:
    return inside ? 1 : 2;
}
