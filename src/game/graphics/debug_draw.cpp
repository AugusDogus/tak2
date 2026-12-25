// Lines, boxes, spheres and other shapes for debugging. The colour is a DebugColor.
#include "game/functions.h"
#include "game/gfx.h"
#include "math/color.h"

extern "C" {
// Line.
void DebugDraw__Line_801BDA74(const Vec3f& a, const Vec3f& b, int color) {
    Color c;
    DebugDraw__GetColor(color, &c);
    DebugDraw__QueueLine(&a, &b, &c);
}

// Line in an opaque colour given as red, green and blue from 0 to 1.
void DebugDraw__LineRgb(const Vec3f& a, const Vec3f& b, const Vec3f& rgb) {
    Color c;
    c.a = 255;
    c.r = (int)(rgb.x * 255.0f);
    c.g = (int)(rgb.y * 255.0f);
    c.b = (int)(rgb.z * 255.0f);
    DebugDraw__QueueLine(&a, &b, &c);
}

// Point in such a colour. The game does not use this function, only its constant is left: this code is a guess.
void DebugDraw__DroppedPointRgb(const Vec3f& p, const Vec3f& rgb, float size) {
    Color c;
    c.a = 255;
    c.r = (int)(rgb.x * 255.0f);
    c.g = (int)(rgb.y * 255.0f);
    c.b = (int)(rgb.z * 255.0f);
    DebugDraw__Point_802B58C0(&p, size, &c);
}

// Point.
void DebugDraw__Point_801BDB48(const Vec3f& p, int color, float size) {
    Color c;
    DebugDraw__GetColor(color, &c);
    DebugDraw__Point_802B58C0(&p, size, &c);
}

// Sphere.
void DebugDraw__Sphere_801BDB9C(const Vec3f& center, int color, float radius) {
    Color c;
    DebugDraw__GetColor(color, &c);
    DebugDraw__Sphere_802B58C4(&center, radius, &c);
}

// Corner i of a box: bit 0 is x, bit 1 is y, bit 2 is z. Macros, because an inline function would address the corners
// through a pointer.
#define SET_BOX_CORNERS(c, lo, hi) \
    c[0].Set(lo.x, lo.y, lo.z); \
    c[1].Set(hi.x, lo.y, lo.z); \
    c[2].Set(lo.x, hi.y, lo.z); \
    c[3].Set(hi.x, hi.y, lo.z); \
    c[4].Set(lo.x, lo.y, hi.z); \
    c[5].Set(hi.x, lo.y, hi.z); \
    c[6].Set(lo.x, hi.y, hi.z); \
    c[7].Set(hi.x, hi.y, hi.z)

#define DRAW_BOX_EDGES(c, color) \
    DebugDraw__Line_801BDA74(c[0], c[1], color); \
    DebugDraw__Line_801BDA74(c[1], c[3], color); \
    DebugDraw__Line_801BDA74(c[3], c[2], color); \
    DebugDraw__Line_801BDA74(c[2], c[0], color); \
    DebugDraw__Line_801BDA74(c[4], c[5], color); \
    DebugDraw__Line_801BDA74(c[5], c[7], color); \
    DebugDraw__Line_801BDA74(c[7], c[6], color); \
    DebugDraw__Line_801BDA74(c[6], c[4], color); \
    DebugDraw__Line_801BDA74(c[0], c[4], color); \
    DebugDraw__Line_801BDA74(c[1], c[5], color); \
    DebugDraw__Line_801BDA74(c[2], c[6], color); \
    DebugDraw__Line_801BDA74(c[3], c[7], color)

// Box, turned by `rot` and then moved by `offset`; either may be null.
void DebugDraw__Box(const Vec3f& lo, const Vec3f& hi, const Mtx33* rot, const Vec3f* offset, int color) {
    Vec3f corners[8];
    SET_BOX_CORNERS(corners, lo, hi);
    if (rot) {
        for (int i = 0; i < 8; i++) corners[i] = corners[i] * *rot;
    }
    if (offset) {
        for (int i = 0; i < 8; i++) corners[i] += *offset;
    }
    DRAW_BOX_EDGES(corners, color);
}

// Box in the space of `mtx`.
void DebugDraw__BoxTransformed(const Vec3f& lo, const Vec3f& hi, const Mtx44& mtx, int color) {
    Vec3f corners[8];
    SET_BOX_CORNERS(corners, lo, hi);
    for (int i = 0; i < 8; i++) corners[i] = mtx.Transform(corners[i]);
    DRAW_BOX_EDGES(corners, color);
}

// Line from p along dir * scale with a point at its end.
void DebugDraw__Vector(const Vec3f& p, const Vec3f& dir, int color, float scale) {
    Vec3f end = p + dir * scale;
    DebugDraw__Line_801BDA74(p, end, color);
    DebugDraw__Point_801BDB48(end, color, 0.05f);
}

// Point of a surface: its normal forwards and backwards, each `size` long, and in the plane a cross in a square of
// twice that size.
void DebugDraw__SurfacePoint(const Vec3f& p, const Vec3f& normal, int frontColor, int backColor, int planeColor, float size) {
    Vec3f u, n, v;
    float l = sqrtf(normal.y * normal.y + normal.z * normal.z);
    if (IsZero(l, 1.0f)) {
        l = 1.0f / sqrtf(normal.y * normal.y + normal.x * normal.x);
        u.Set(normal.y * l, -normal.x * l, 0.0f);
        v = Cross(u, normal);
    } else {
        l = 1.0f / l;
        v.Set(0.0f, -normal.z * l, normal.y * l);
        u = Cross(normal, v);
    }
    u *= size;
    n = normal * size;
    v *= size;
    DebugDraw__Line_801BDA74(p, p + n, frontColor);
    DebugDraw__Line_801BDA74(p, p - n, backColor);
    DebugDraw__Line_801BDA74(p - u, p + u, planeColor);
    DebugDraw__Line_801BDA74(p - v, p + v, planeColor);
    DebugDraw__Line_801BDA74(p - v - u, p - v + u, planeColor);
    DebugDraw__Line_801BDA74(p + v - u, p + v + u, planeColor);
    DebugDraw__Line_801BDA74(p - v - u, p + v - u, planeColor);
    DebugDraw__Line_801BDA74(p - v + u, p + v + u, planeColor);
}

// Line with an arrowhead of the given size. The game does not use this function, only its constants are left: this code is a guess.
void DebugDraw__DroppedArrow(const Vec3f& from, const Vec3f& to, int color, float size) {
    Vec3f dir = to - from;
    dir *= 1.0f / dir.Length();
    Vec3f side;
    if (dir.y > 0.9995f || dir.y < -0.9995f) side.Set(1.0f, 0.0f, 0.0f);
    else side = Cross(dir, Vec3f(0.0f, 1.0f, 0.0f));
    side *= size * 0.5f;
    Vec3f base = to - dir * size;
    DebugDraw__Line_801BDA74(from, to, color);
    DebugDraw__Line_801BDA74(to, base + side, color);
    DebugDraw__Line_801BDA74(to, base - side, color);
}

// In fact a capsule: the ends are half spheres.
void DebugDraw__Cylinder(const Vec3f& a, const Vec3f& b, int color, float radius) {
    Color c;
    DebugDraw__GetColor(color, &c);
    DebugDraw__Capsule(&a, &b, radius, &c);
}

// Triangle as an inner triangle with lines from its corners to a, b and c. The distance between the sides is `inset`, at
// most the part `fraction` (0 to 1) of the radius of the inscribed circle. A triangle with a side of length 0 is only
// outlined.
void DebugDraw__Triangle(const Vec3f& a, const Vec3f& b, const Vec3f& c, int color, float inset, float fraction) {
    Color rgba;
    DebugDraw__GetColor(color, &rgba);
    Vec3f ab = b - a;
    Vec3f bc = c - b;
    Vec3f ca = a - c;
    float abLength = ab.Length();
    float bcLength = bc.Length();
    float caLength = ca.Length();
    if (IsZero(abLength, 1.0f) || IsZero(bcLength, 1.0f) || IsZero(caLength, 1.0f)) {
        DebugDraw__QueueLine(&a, &b, &rgba);
        DebugDraw__QueueLine(&b, &c, &rgba);
        DebugDraw__QueueLine(&c, &a, &rgba);
        return;
    }
    ab *= 1.0f / abLength;
    bc *= 1.0f / bcLength;
    ca *= 1.0f / caLength;
    float radius = sqrtf((bcLength + caLength - abLength) * (caLength + abLength - bcLength) * (abLength + bcLength - caLength) /
                         (abLength + bcLength + caLength)) * 0.5f;
    if (fraction <= 0.0f) radius = 0.0f;
    else if (fraction < 1.0f) radius *= fraction;
    Vec3f inward;
    if (inset < radius) inward.Set(0.0f, inset, 0.0f);
    else inward.Set(0.0f, radius, 0.0f);
    // From the two longer sides.
    Vec3f normal;
    if (abLength < bcLength) {
        if (abLength < caLength) normal = Cross(ca, -bc);
        else normal = Cross(bc, -ab);
    } else {
        if (bcLength < caLength) normal = Cross(ab, -ca);
        else normal = Cross(bc, -ab);
    }
    float normalLength = normal.Length();
    normal *= 1.0f / normalLength;
    // For each corner the columns of m are the sum of the directions of its two sides, the direction across one of them, and
    // the normal. (0, d, 0) times the inverse then leads along the bisector to the point at the distance d from both sides.
    Mtx33 m, inverse;
    Vec3f innerA;
    m.SetCol(2, normal);
    m.SetCol(0, ab + ca);
    m.SetCol(1, Cross(normal, ab));
    if (Matrix3__Invert(&m, &inverse)) innerA = a + inward * inverse;
    else innerA = a;
    Vec3f innerB;
    m.SetCol(0, bc + ab);
    m.SetCol(1, Cross(normal, bc));
    if (Matrix3__Invert(&m, &inverse)) innerB = b + inward * inverse;
    else innerB = b;
    Vec3f innerC;
    m.SetCol(0, ca + bc);
    m.SetCol(1, Cross(normal, ca));
    if (Matrix3__Invert(&m, &inverse)) innerC = c + inward * inverse;
    else innerC = c;
    DebugDraw__QueueLine(&a, &innerA, &rgba);
    DebugDraw__QueueLine(&b, &innerB, &rgba);
    DebugDraw__QueueLine(&c, &innerC, &rgba);
    DebugDraw__QueueLine(&innerA, &innerB, &rgba);
    DebugDraw__QueueLine(&innerB, &innerC, &rgba);
    DebugDraw__QueueLine(&innerC, &innerA, &rgba);
}

// The bytes of a DebugColor. Any other number is an opaque black.
void DebugDraw__GetColor(int color, Color* out) {
    memset(out, 0, sizeof(Color));
    out->a = 255;
    switch (color) {
    case kDebugRed: out->r = 255; break;
    case kDebugGreen: out->g = 255; break;
    case kDebugBlue: out->b = 255; break;
    case kDebugCyan: out->b = 255; out->g = 255; break;
    case kDebugMagenta: out->b = 255; out->r = 255; break;
    case kDebugYellow: out->g = 255; out->r = 255; break;
    case kDebugWhite: out->r = 255; out->g = 255; out->b = 255; break;
    case kDebugBlack: out->r = 0; out->g = 0; out->b = 0; break;
    case kDebugClearRed: out->r = 255; out->a = 0x40; break;
    case kDebugClearGreen: out->g = 255; out->a = 0x40; break;
    case kDebugClearBlue: out->b = 255; out->a = 0x40; break;
    case kDebugClearCyan: out->b = 255; out->g = 255; out->a = 0x40; break;
    case kDebugClearMagenta: out->b = 255; out->r = 255; out->a = 0x40; break;
    case kDebugClearYellow: out->g = 255; out->r = 255; out->a = 0x40; break;
    case kDebugClearWhite: out->r = 255; out->g = 255; out->b = 255; out->a = 0x40; break;
    case kDebugClearBlack: out->r = 0; out->g = 0; out->b = 0; out->a = 0x40; break;
    case kDebugInvisible: out->r = 0; out->g = 0; out->b = 0; out->a = 0; break;
    }
}
}
