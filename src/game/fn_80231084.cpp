#include "port/types.h"
#include "math/vec.h"
static inline F32 Swap(F32 in)
{
    F32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline S32 Swap(S32 in)
{
    S32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U32 Swap(U32 in)
{
    U32 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[3];
    o[1] = i[2];
    o[2] = i[1];
    o[3] = i[0];
    return out;
}
static inline U16 Swap(U16 in)
{
    U16 out;
    char* i = (char*)&in;
    char* o = (char*)&out;
    o[0] = i[1];
    o[1] = i[0];
    return out;
}
template <class T> static inline void SwapAt(T* p) { *p = Swap(*p); }
static inline void SwapV(Vec3f* v)
{
    v->x = Swap(v->x);
    v->y = Swap(v->y);
    v->z = Swap(v->z);
}
struct Tri {
    S32 kind;
    Vec3f a, b;
    F32 d;
    GP(Vec3f) verts;
    GP(Vec3f) normal;
    Vec3f v[3];
    Vec3f n;
    U16 id;
};
// Byte-swaps one collision triangle and sets its two pointers.
extern "C" void fn_80231084(Tri* t)
{
    if (Swap(t->kind) != 2) return;
    t->id = Swap(t->id);
    SwapV(&t->n);
    Vec3f* v = t->v;
    t->v[0].x = Swap(t->v[0].x);
    t->v[0].y = Swap(t->v[0].y);
    t->v[0].z = Swap(t->v[0].z);
    t->v[1].x = Swap(t->v[1].x);
    t->v[1].y = Swap(t->v[1].y);
    t->v[1].z = Swap(t->v[1].z);
    t->v[2].x = Swap(t->v[2].x);
    t->v[2].y = Swap(t->v[2].y);
    t->v[2].z = Swap(t->v[2].z);
    t->kind = Swap(t->kind);
    SwapV(&t->a);
    SwapV(&t->b);
    t->d = Swap(t->d);
    t->verts = v;
    t->normal = &t->n;
}
