#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Mtx33 { F32 m[9]; };
struct Vec3f {
    F32 x, y, z;
    Vec3f() {}
    Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; }
    Vec3f operator+(const Vec3f& o) const { return Vec3f(x + o.x, y + o.y, z + o.z); }
    Vec3f operator+(float k) const { return Vec3f(x + k, y + k, z + k); }
    Vec3f operator-(const Vec3f& o) const { return Vec3f(x - o.x, y - o.y, z - o.z); }
    Vec3f operator*(const Vec3f& o) const { return Vec3f(x * o.x, y * o.y, z * o.z); }
    Vec3f operator*(float s) const { return Vec3f(x * s, y * s, z * s); }
    Vec3f operator*(const Mtx33& M) const {
        return Vec3f(x * M.m[0] + y * M.m[3] + z * M.m[6],
                     x * M.m[1] + y * M.m[4] + z * M.m[7],
                     x * M.m[2] + y * M.m[5] + z * M.m[8]);
    }
    Vec3f operator+=(const Vec3f& o) { Vec3f t = *this + o; *this = t; return t; }
    Vec3f operator+=(float k) { Vec3f t = *this + k; *this = t; return t; }
    float Sum() const { return x + y + z; }
    const Vec3f& Ref() const { return *this; }
};
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
static inline Vec3f operator*(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
struct Mesh { char pad0[0x14]; GP(U16) hullVerts; };
struct Particle { S32 pad0; Vec3f pos; char pad10[0xc]; F32 radius; char pad20[4]; };
struct Body { char pad0[0x40]; Vec3f up; };
struct Cloth {
    char pad0[4];
    GP(Mesh) mesh;
    char pad8[4];
    GP(Particle) parts;
    char pad10[0x34];
    GP(Body) body;
    Vec3f& Pos(int i) { return parts[i].pos; }
};
struct BoxShape {
    char pad0[0x10];
    Vec3f half;
    char pad1c[4];
    GP(Mtx33) rot;
    GP(Vec3f) center;
    void ToLocal(Vec3f& r, const Vec3f& v) const { r = *rot * (v - *center); }
    void ToWorld(Vec3f& r, const Vec3f& v) const { r = v * *rot + *center; }
};
// The corner of a box with half extents h that lies furthest along dir, in world space.
static inline void Corner(Vec3f& far, BoxShape* b, const Vec3f& h, const Vec3f& dir)
{
    Vec3f d = *b->rot * dir;
    far = h;
    if (!(d.x >= 0.0f)) far.x = -far.x;
    if (!(d.y >= 0.0f)) far.y = -far.y;
    if (!(d.z >= 0.0f)) far.z = -far.z;
    b->ToWorld(far, far);
}
// Pushes one cloth particle out of an oriented box: along the cloth's axis, or through the nearest face.
extern "C" void fn_8027F898(Cloth* o, BoxShape* b, int idx, int along)
{
    int vi = o->mesh->hullVerts[idx];
    Vec3f p;
    b->ToLocal(p, o->Pos(vi));
    Vec3f h = b->half;
    h += o->parts[vi].radius;
    if (p.x <= -h.x || p.x >= h.x || Z(p) <= -h.z || Z(p) >= h.z || Y(p) <= -h.y || Y(p) >= h.y)
        return;
    if (along) {
        Vec3f far;
        Corner(far, b, h, o->body->up);
        float t = Dot(o->body->up, (far - o->Pos(vi)).Ref());
        if (t > 0.0f)
            o->Pos(vi) += o->body->up * t;
    } else {
        F32 dist[6];
        dist[0] = p.x + h.x;
        dist[1] = Y(p) + h.y;
        dist[2] = Z(p) + h.z;
        dist[3] = h.x - p.x;
        dist[4] = h.y - Y(p);
        dist[5] = h.z - Z(p);
        int best = 0;
        for (int i = 1; i < 6; i++)
            if (dist[i] < dist[best])
                best = i;
        switch (best) {
        case 0: p.x = -h.x; break;
        case 1: SetY(p, -h.y); break;
        case 2: SetZ(p, -h.z); break;
        case 3: p.x = h.x; break;
        case 4: SetY(p, h.y); break;
        default: SetZ(p, h.z); break;
        }
        b->ToWorld(o->Pos(vi), p);
    }
}
