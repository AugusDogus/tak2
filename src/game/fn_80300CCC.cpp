// ppcdiff-run: --sane PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_FEWVALS=3
// ppcdiff-run: --sane PPC_ARGS=a2=1,a3=2
// ppcdiff-run: PPC_ARGS=a2=0,a3=1
#include "port/types.h"
#include "math/vec.h"
// Vertex buffer of one water layer.
struct Mesh {
    char pad[0x24];
    S32 stride;         // +0x24
    char pad28[0x2c - 0x28];
    GP(char) verts;     // +0x2c
    char pad30[0x44 - 0x30];
    S32 uvOffset;       // +0x44
    void SetUV(int i, float u, float v) {
        F32* d = (F32*)(verts + (i * stride + uvOffset));
        d[0] = u;
        d[1] = v;
    }
};
struct Layer { char pad[0x40]; Vec3f dir; char pad4c[0x60 - 0x4c]; };
struct Water { char pad[0x1d8]; GP(Layer) layers; char pad1dc[0x1f0 - 0x1dc]; GP(Mesh) mesh[1]; Mesh* MeshAt(int i) { return PORT_F(GP(Mesh), (char*)this + i * 4, 0x1f0); } };
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) { Vec3f r; Self(r).Set(a.y * b.z - b.y * a.z, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y); return r; }
static inline float Clamp(float v, float lo, float hi) { if (v < lo) return lo; if (v > hi) return hi; return v; }
// Highlight of vertex `vi` in layer `layer`: the light direction mirrored about the normal n against the view vector v.
extern "C" void fn_80300CCC(Water* o, int layer, int vi, Vec3f* w, Vec3f* n, Vec3f* v)
{
    Vec3f r = *n * (2.0f * Dot(*n, o->layers[layer].dir)) - o->layers[layer].dir;
    float d = Dot(r, *v);
    Vec3f c = Cross(r, *v);
    float s = Dot(c, *n);   // not used, but its products are stored in the original
    float k = 2.0f * (d * d - 0.75f);
    float k1 = Clamp(k, 0.0f, 1.0f);
    o->MeshAt(layer)->SetUV(vi, k1, k1);
}
