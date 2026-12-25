#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_801B751C=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_80201A74=0 PPC_FEWVALS=2
// ppcdiff-run: PPC_SEEDSTUB=1
#include "math/vec.h"
#include "game/alloc.h"
struct Catenary { F32 f0, f4, f8, mid; };
struct Node { char pad[0x28]; Vec3f pos; };                   // 0x34 bytes
struct Link { F32 lenSq; char pad[0x6c - 4]; };
struct Sim { char pad0[8]; S32 count; GP(Node) nodes; char pad1[0x3c - 0x10]; GP(Link) links;
    float Length(int i) const { return fn_8018CF54(links[i].lenSq); }
    int Count() const { return count; }
    const Vec3f& Pos(int i) const { return nodes[i].pos; }
};
struct Rope {
    char pad0[0x40c]; Sim sim; char pad1[0x5f0 - 0x44c];
    S32 cur; GP(Vec3f) pts;                                   // 0x5f0, 0x5f4
};
extern "C" {
float fn_8018C46C(float);                // exp
float fn_8030BA8C(float);                // log
Catenary* fn_80201A4C(Catenary* c);      // constructor
int fn_80201A74(Catenary* c, float total, float horiz, float dy);
int fn_801B751C(Catenary* c, F32* scale, float tol1, float tol2, int iters);
void fn_80200E94(Rope* o);
}
inline float Cosh(float x) { return (fn_8018C46C(x) + fn_8018C46C(-x)) * 0.5f; }
inline float Sinh(float x) { return (fn_8018C46C(x) - fn_8018C46C(-x)) * 0.5f; }
inline float Asinh(float x) { return fn_8030BA8C(x + fn_8018CF54(x * x + 1.0f)); }
inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }

inline float X(const Vec3f& v) { return v.x; }
inline float Y(const Vec3f& v) { return v.y; }
inline float Z(const Vec3f& v) { return v.z; }
inline void SetZ(Vec3f& v, float z) { v.z = z; }

// Lays the rope points out as a catenary from the first node to `t` when the solver succeeds, else as they are;
// the points after the current one hang down from `t`.
extern "C" void fn_8020099C(Rope* o, Vec3f* t)
{
    int i;
    float sum = 0.0f;
    for (i = 1; i <= o->cur; i++) sum += o->sim.Length(i);
    Vec3f d = *t - o->sim.Pos(0);
    Catenary st;
    fn_80201A4C(&st);
    float len = LenXZ(d);
    F32 scale = 1.0f;
    if (!fn_80201A74(&st, sum, len, Y(d)) || !fn_801B751C(&st, &scale, 0.01f, 0.005f, 100)) {
        if (!o->pts) o->pts = new Vec3f[o->sim.Count()];
        for (i = 0; i < o->sim.Count(); i++) o->pts[i] = o->sim.Pos(i);
        o->pts[o->cur] = *t;
        fn_80200E94(o);
        return;
    }
    if (!IsZero(len, 1.0f)) {
        float inv = 1.0f / len;
        d.x *= inv;
        SetZ(d, Z(d) * inv);
    } else {
        d.x = 0.0f;
        SetZ(d, 0.0f);
    }
    float half = len * 0.5f / scale - st.mid;
    float c0 = scale * Cosh(half);
    float s0 = scale * Sinh(half);
    if (!o->pts) o->pts = new Vec3f[o->sim.Count()];
    o->pts[0] = o->sim.Pos(0);
    sum = 0.0f;
    for (i = 1; i < o->cur; i++) {
        sum += o->sim.Length(i);
        float u = Asinh((sum - s0) / scale);
        o->pts[i].y = Y(o->pts[0]) + scale * Cosh(u) - c0;
        float w = scale * (u + half);
        o->pts[i].x = X(o->pts[0]) + w * d.x;
        o->pts[i].z = Z(o->pts[0]) + w * Z(d);
    }
    o->pts[o->cur] = *t;
    sum = 0.0f;
    for (i = o->cur + 1; i < o->sim.Count(); i++) {
        sum += o->sim.Length(i);
        o->pts[i].Set(t->x, t->y - sum, t->z);
    }
    fn_80200E94(o);
}
