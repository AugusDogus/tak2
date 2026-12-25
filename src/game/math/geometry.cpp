// Fitting planes to points, the mirror image of a point, and cubic Bezier curves.
#define OWNS_801C6F7C
#include "game/functions.h"
#include "game/path.h"
#include "math/geom.h"

extern "C" void Bezier__Evaluate(const Vec3f* p0, const Vec3f* p1, const Vec3f* p2, const Vec3f* p3, Vec3f* point, Vec3f* tangent, float t);

// The matrix times the column v.
static inline Vec3f TimesColumn(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}

// Results of the two fits.
enum {
    kFitDefault = 0,        // no points (Points__FitPlaneAlongAxis: or axis has no length); the normal is up, or the direction across axis next to it
    kFitPoint = 1,          // the points are at one place, seen along up (Points__FitPlaneAlongAxis: along up and axis)
    kFitLine = 2,           // all points on one line, the plane contains it
    kFitDone = 3
};

// Fits a plane to points by least squares of the distances along up. center is the mean of the points, normal has length 1 and
// is on the side of up. An up without length counts as +y.
extern "C" int Points__FitPlane(unsigned count, const Vec3f* points, const Vec3f* up, Vec3f* center, Vec3f* normal)
{
    Vec3f axis;
    float len = up->Length();
    if (IsZero(len, 1.0f)) axis.Set(0.0f, 1.0f, 0.0f);
    else axis = *up * (1.0f / len);

    // side: a direction across the axis, from the coordinate axis that is farthest from it.
    Vec3f side;
    int smallest = 0;
    float least = __builtin_fabsf(X(axis));
    float ay = __builtin_fabsf(Y(axis));
    if (ay < least) { least = ay; smallest = 1; }
    float az = __builtin_fabsf(Z(axis));
    if (az < least) smallest = 2;
    switch (smallest) {
    case 0: side.Set(0.0f, Z(axis), -Y(axis)); break;
    case 1: side.Set(-Z(axis), 0.0f, X(axis)); break;
    default: side.Set(Y(axis), -X(axis), 0.0f); break;
    }
    if (count == 0) {
        center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
        *normal = axis;
        return kFitDefault;
    }
    NormFast(side);

    // The frame in which up is y.
    Mtx33 frame;
    frame.SetCol(0, side);
    frame.SetCol(1, axis);
    frame.SetCol(2, Cross(side, axis));

    center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
    unsigned i;
    for (i = 0; i < count; i++) *center += points[i];
    *center *= 1.0f / (float)count;

    Vec3f p;
    float xx = 0.0f, xy = 0.0f, xz = 0.0f, yz = 0.0f, zz = 0.0f;
    for (i = 0; i < count; i++) {
        p = (points[i] - *center) * frame;
        xx += p.x * p.x;
        xy += p.x * p.y;
        xz += p.x * p.z;
        yz += p.y * p.z;
        zz += p.z * p.z;
    }
    if (xx < 0.0001f && zz < 0.0001f) {
        *normal = axis;
        return kFitPoint;
    }
    normal->x = xz * yz - zz * xy;
    normal->y = xx * zz - xz * xz;
    normal->z = xz * xy - yz * xx;
    if (normal->y < 0.0f) Negate(*normal);
    float l = normal->Length();
    if (IsZero(l, 1.0f)) {
        if (xx > zz) {
            normal->x = -xx * xy;
            normal->y = xx * xx + xz * xz;
            normal->z = -xy * xz;
        } else {
            normal->x = -xz * yz;
            normal->y = zz * zz + xz * xz;
            normal->z = -yz * zz;
        }
        if (normal->y < 0.0f) Negate(*normal);
        *normal = TimesColumn(frame, Unit(*normal));
        return kFitLine;
    }
    *normal = TimesColumn(frame, *normal * (1.0f / l));
    return kFitDone;
}

// Fits a plane that is parallel to axis (of length 1) to points by least squares of the distances along up. center is the mean
// of the points, normal has length 1 and is on the side of up. Never returns kFitLine.
extern "C" int Points__FitPlaneAlongAxis(unsigned count, const Vec3f* points, const Vec3f* up, const Vec3f* axis, Vec3f* center, Vec3f* normal)
{
    center->x = 0.0f; center->y = 0.0f; center->z = 0.0f;
    int result = kFitDefault;
    Vec3f side = Cross(*axis, *up);
    if (Dot(side, side) < 0.0001f) {
        // up is along the axis: any direction across it.
        Vec3f size = Abs(*axis);
        if (size.x < size.y) {
            if (size.x < size.z) side.Set(0.0f, axis->z, -axis->y);
            else side.Set(axis->y, -axis->x, 0.0f);
        } else {
            if (size.y < size.z) side.Set(-axis->z, 0.0f, axis->x);
            else side.Set(axis->y, -axis->x, 0.0f);
        }
    }
    *normal = Cross(side, *axis);
    if (count) {
        unsigned i;
        for (i = 0; i < count; i++) *center += points[i];
        *center *= 1.0f / (float)count;
        float meanD = Dot(*normal, *center);
        float meanS = Dot(side, *center);
        float ds = 0.0f, ss = 0.0f;
        for (i = 0; i < count; i++) {
            float d = Dot(*normal, points[i]) - meanD;
            float s = Dot(side, points[i]) - meanS;
            ds += d * s;
            ss += s * s;
        }
        if (!IsZero(ss, ds)) {
            *normal -= side * (ds / ss);
            result = kFitDone;
        } else {
            result = kFitPoint;
        }
    }
    if (!Normalize(*normal)) {
        result = kFitDefault;
        Vec3f size = Abs(*axis);
        if (size.x < size.y) {
            if (size.x < size.z) normal->Set(0.0f, axis->z, -axis->y);
            else normal->Set(axis->y, -axis->x, 0.0f);
        } else {
            // The last sign is wrong in the original: this vector is not across the axis.
            if (size.y < size.z) normal->Set(-axis->z, 0.0f, -axis->x);
            else normal->Set(axis->y, -axis->x, 0.0f);
        }
        if (!Normalize(*normal)) {
            *normal = *up;
            if (!Normalize(*normal)) normal->Set(0.0f, 1.0f, 0.0f);
        }
    }
    return result;
}

// Mirrors a point at a plane.
extern "C" void Plane__MirrorPoint(const Plane* plane, const Vec3f* point, Vec3f* out)
{
    float d = Dot(plane->n, *point) + plane->d;
    *out = *point - plane->n * (d + d);
}

// Point and tangent of a curve, see Bezier__Evaluate.
extern "C" void BezierCurve__Evaluate(const BezierCurve* curve, Vec3f* point, Vec3f* tangent, float t)
{
    Bezier__Evaluate(&curve->p[0], &curve->p[1], &curve->p[2], &curve->p[3], point, tangent, t);
}

// Point of a cubic Bezier curve at t, limited to 0..1, and the tangent there with length 1. Both results are optional.
extern "C" void Bezier__Evaluate(const Vec3f* p0, const Vec3f* p1, const Vec3f* p2, const Vec3f* p3, Vec3f* point, Vec3f* tangent, float t)
{
    if (t < 0.0f) t = 0.0f;
    else if (t > 1.0f) t = 1.0f;
    Vec3f a, b, c, ab, bc, d;
    a = (*p1 - *p0) * t + *p0;
    b = (*p2 - *p1) * t + *p1;
    c = (*p3 - *p2) * t + *p2;
    ab = (b - a) * t + a;
    bc = (c - b) * t + b;
    d = bc - ab;
    if (tangent) *tangent = Unit(d);
    if (point) *point = d * t + ab;
}
