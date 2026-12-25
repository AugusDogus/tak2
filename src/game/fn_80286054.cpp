#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
extern "C" int fn_8020E6CC(const M4*, M4*);     // inverse
struct M4 {
    F32 m[4][4];
    M4() {}
    M4& operator=(const M4& o)
    {
        m[0][0] = o.m[0][0];
        m[0][1] = o.m[0][1];
        m[0][2] = o.m[0][2];
        m[0][3] = o.m[0][3];
        m[1][0] = o.m[1][0];
        m[1][1] = o.m[1][1];
        m[1][2] = o.m[1][2];
        m[1][3] = o.m[1][3];
        m[2][0] = o.m[2][0];
        m[2][1] = o.m[2][1];
        m[2][2] = o.m[2][2];
        m[2][3] = o.m[2][3];
        m[3][0] = o.m[3][0];
        m[3][1] = o.m[3][1];
        m[3][2] = o.m[3][2];
        m[3][3] = o.m[3][3];
        return *this;
    }
    // *this = a * b for affine matrices
    void Mul(const M4& a, const M4& b)
    {
        PORT_TEMP0(M4, t);
        float b00 = b.m[0][0];
        float b10 = b.m[1][0];
        float b20 = b.m[2][0];
        float b30 = b.m[3][0];
        float b01 = b.m[0][1];
        float b11 = b.m[1][1];
        float b21 = b.m[2][1];
        float b31 = b.m[3][1];
        float b02 = b.m[0][2];
        float b12 = b.m[1][2];
        float b22 = b.m[2][2];
        float b32 = b.m[3][2];
        float x, y, z;
        x = a.m[0][0];
        y = a.m[0][1];
        z = a.m[0][2];
        t.m[0][0] = x * b00 + y * b10 + z * b20;
        t.m[0][1] = x * b01 + y * b11 + z * b21;
        t.m[0][2] = x * b02 + y * b12 + z * b22;
        t.m[0][3] = 0.0f;
        x = a.m[1][0];
        y = a.m[1][1];
        z = a.m[1][2];
        t.m[1][0] = x * b00 + y * b10 + z * b20;
        t.m[1][1] = x * b01 + y * b11 + z * b21;
        t.m[1][2] = x * b02 + y * b12 + z * b22;
        t.m[1][3] = 0.0f;
        x = a.m[2][0];
        y = a.m[2][1];
        z = a.m[2][2];
        t.m[2][0] = x * b00 + y * b10 + z * b20;
        t.m[2][1] = x * b01 + y * b11 + z * b21;
        t.m[2][2] = x * b02 + y * b12 + z * b22;
        t.m[2][3] = 0.0f;
        x = a.m[3][0];
        y = a.m[3][1];
        z = a.m[3][2];
        t.m[3][0] = x * b00 + y * b10 + z * b20 + b30;
        t.m[3][1] = x * b01 + y * b11 + z * b21 + b31;
        t.m[3][2] = x * b02 + y * b12 + z * b22 + b32;
        t.m[3][3] = 1.0f;
        Mtx44_Copy(this, &t);
    }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
    void Invert()
    {
        PORT_TEMP0(M4, t);
        if (fn_8020E6CC(this, &t)) *this = t;
    }
};
struct Model { char pad[0x10]; M4 m; };
struct Obj { char pad[0x64]; char name[0x1c]; GP(Model) model; };
struct Node { M4 world; char pad[0xde - 0x40]; U8 index; };
struct Emit {
    S32 id; char pad4[4]; GP(Obj) obj; F32 fc; Vec3f pos; Vec3f local; char pad28[0xc]; GP(Node) node; S16 kind; char pad3a[0x12]; S32 fx;
};
extern "C" {
Emit* fn_8028435C(void);
Vec3f fn_8023BF5C(Obj*, int);
Vec3f CActor_GetBonePos(Obj*, int);
int ParticleEmitter_Create(void*, Vec3f*, const char*, int, int, int, int, int, int);
void fn_8028734C(Emit*);
}
extern "C" int fn_80286054(void* o, Obj* obj, Node* b, float f, float t)
{
    Emit* n = fn_8028435C();
    if (n) {
        Vec3f p0 = fn_8023BF5C(obj, b->index);
        Vec3f p1 = CActor_GetBonePos(obj, b->index);
        n->pos = p0 + (p1 - p0) * t;
        n->node = b;
        PORT_TEMP0(M4, w);
        w.Mul(b->world, obj->model->m);
        w.Invert();
        n->local = w.Transform(n->pos);
        n->fx = ParticleEmitter_Create(o, &n->pos, obj->name, 0, 0, 0, 0, 0, -1);
        if (n->fx) {
            n->obj = obj;
            n->kind = 2;
            n->fc = f;
            return n->id;
        }
        fn_8028734C(n);
    }
    return 0;
}
