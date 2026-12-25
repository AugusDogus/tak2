#include "port/types.h"
#include "math/vec.h"
struct Path { char pad[0x14]; virtual void Q0(); virtual Vec3f Pos(float t); virtual Vec3f Dir(float t); virtual float Nearest(Vec3f p); };
struct M33 : Mtx33 { Vec3f Right() const { return Vec3f(m[0], m[1], m[2]); } Vec3f Fwd() const { return Vec3f(m[6], m[7], m[8]); } };
struct Body { char pad[0x34]; Vec3f pos; M33 rot; Vec3f size; };
static inline float Min(float a, float b) { if (a < b) return a; return b; }
static inline float Max(float a, float b) { if (a > b) return a; return b; }
struct Ent {
    GP(Body) b; char pad[0x14]; F32 lenSq; F32 frac; Vec3f along; Vec3f side; F32 len; GP(Path) path; F32 t;
    void Update()
    {
        lenSq = (b->size * b->size).Ref().Sum();
        along = b->rot.Fwd();
        side = b->rot.Right();
        len = Min(fn_8018CF54(lenSq * frac), 1.0f);
        if (path) t = Max(path->Nearest(b->pos), 0.0f);
    }
};
struct Obj { char pad[0x14]; Ent e[8]; S32 n; };
extern "C" void fn_802EEBBC(Obj* o)
{
    for (int i = 0; i < o->n; i++) o->e[i].Update();
}
