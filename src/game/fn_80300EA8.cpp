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
    void SetUV(int i, const Vec3f& r) {
        float u = r.x, v = r.z;
        F32* d = (F32*)(verts + (i * stride + uvOffset));
        d[0] = u;
        d[1] = v;
    }
};
static inline float Dot(const Vec3f& a, const Vec3f& b) { return (a * b).Ref().Sum(); }
static inline Vec3f Reflect(const Vec3f& n, const Vec3f& v) { return n * (2.0f * Dot(n, v)) - v; }
// Environment-map coordinate of vertex `vi` in layer `layer` (layer meshes at +0x1f0): the view vector mirrored about the normal.
extern "C" void fn_80300EA8(char* o, int layer, int vi, Vec3f* n, Vec3f* v) {
    Vec3f r = Reflect(*n, *v);
    PORT_F(GP(Mesh), o + layer * 4, 0x1f0)->SetUV(vi, r);
}
