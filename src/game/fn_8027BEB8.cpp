#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "math/vec.h"
struct Def { char pad0[0x10]; U16 end; char pad12[0xa]; };
struct Model { char pad0[4]; GP(Def) defs; char pad8[0x14]; GP(U16) corners; };
struct Obj {
    S32 pad0;
    GP(Model) model;
    virtual void v();
};
typedef Vec3f* (Obj::*Fold)(int);
static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetCross(Vec3f& r, const Vec3f& a, const Vec3f& b) { r.Set(Y(a) * Z(b) - Y(b) * Z(a), -(X(a) * Z(b) - X(b) * Z(a)), X(a) * Y(b) - X(b) * Y(a)); }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; SetCross(r, a, b); return r; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline void Norm(Vec3f& d) { float l = d.Length(); d *= 1.0f / l; }
static inline Vec3f Unit(const Vec3f& v) { Vec3f d(v); Norm(Self(d)); return d; }
// Polygon normal (area-weighted) from a fan of vertices delivered by a member-function callback.
extern "C" int fn_8027BEB8(Obj* o, int poly, Vec3f* out, Fold cb)
{
    Vec3f* org = (o->*cb)(poly);
    int found = 0;
    Vec3f sum;
    Zero(sum);
    unsigned start = poly ? o->model->defs[poly - 1].end : 0;
    unsigned i;
    int state = 0;
    Vec3f* ring[3];
    Vec3f a, b;
    for (i = start; i < o->model->defs[poly].end; i++) {
        ring[i % 3] = (o->*cb)(o->model->corners[i] & 0x7fff);
        if (state == 2) {
            a = *ring[(i - 2) % 3] - *ring[i % 3];
            b = *ring[(i - 1) % 3] - *org;
            sum += Cross(a, b);
            found = 1;
            state = (o->model->corners[i] & 0x8000) ? 0 : 1;
        } else if (o->model->corners[i] & 0x8000) {
            if (i != start) {
                a = *ring[(i - 1) % 3] - *org;
                b = *ring[i % 3] - *org;
                sum += Cross(a, b);
                found = 1;
            }
            state = 0;
        } else
            state++;
    }
    switch (state) {
    case 1: {
        a = *ring[(i - 1) % 3] - *org;
        b = *(o->*cb)(o->model->corners[start] & 0x7fff) - *org;
        sum += Cross(a, b);
        found = 1;
        break;
    }
    case 2: {
        a = *ring[(i - 2) % 3] - *(o->*cb)(o->model->corners[start] & 0x7fff);
        b = *ring[(i - 1) % 3] - *org;
        sum += Cross(a, b);
        found = 1;
    }
    }
    if (found) {
        *out = Unit(sum);
        return 1;
    }
    return 0;
}
