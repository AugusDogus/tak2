#include "port/types.h"
// ppcdiff-plain: off random e is unaligned (e=2) so the original/ours overlapping partial-word stores differ only by order; real e is an aligned pool entry
// ppcdiff-run: PPC_RET=fn_80298F88=0x91500000
#include "math/vec.h"
struct M44 {
    F32 m[4][4];
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Mesh {
    S32 kind;
    Vec3f center;
    F32 radius;
    Vec3f max;
    Vec3f min;
};
struct Actor {
    char pad[0x10];
    M44 mat;
    Vec3f pos;
    char pad5c[0x78 - 0x5c];
    GP(Mesh) mesh;
};
struct Reflector {
    GP(Reflector) next;
    GP(Actor) actor;
    U16 tex;
    Vec3f pos;
    Vec3f bottom;
    Vec3f top;
    Vec3f left;
    Vec3f right;
    Vec3f normal;
    F32 dist;
    char pad58[0x98 - 0x58];
    S32 width;
    S32 height;
    S32 id;
};
extern "C" {
extern char lbl_803D6F68[];  // list of used entries
Reflector* fn_80298F88(void);
int fn_802BFB58(int id);
int fn_802BFBEC(int id);
void fn_801BBC00(void* list, void* entry);
}
inline Vec3f operator*(const Vec3f& v, const M44& M)
{
    return Vec3f(v.x * M.m[0][0] + v.y * M.m[1][0] + v.z * M.m[2][0] + M.m[3][0],
                 v.x * M.m[0][1] + v.y * M.m[1][1] + v.z * M.m[2][1] + M.m[3][1],
                 v.x * M.m[0][2] + v.y * M.m[1][2] + v.z * M.m[2][2] + M.m[3][2]);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Registers actor as a reflecting surface: plane, centre and the four edge midpoints of its mesh box in world space.
extern "C" int fn_802984A0(Actor* o, int tex)
{
    Reflector* e = fn_80298F88();
    if (!e) return 0;
    e->actor = o;
    e->tex = tex;
    Vec3f z(0.0f, 0.0f, 1.0f);
    e->normal = z * o->mat;
    Vec3f t;
    t = o->mat.Pos();
    e->dist = -(e->normal * t).Sum();
    e->pos = o->pos;
    e->left = o->mesh->center;
    e->left.x = o->mesh->min.x;
    e->right = o->mesh->center;
    e->right.x = o->mesh->max.x;
    e->bottom = o->mesh->center;
    SetY(e->bottom, o->mesh->min.y);
    e->top = o->mesh->center;
    SetY(e->top, o->mesh->max.y);
    e->left = e->left * o->mat;
    e->right = e->right * o->mat;
    e->bottom = e->bottom * o->mat;
    e->top = e->top * o->mat;
    e->width = fn_802BFB58(tex);
    e->height = fn_802BFBEC(tex);
    fn_801BBC00(lbl_803D6F68, e);
    return e->id;
}
