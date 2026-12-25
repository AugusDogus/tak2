#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" int fn_8000FBA0(M4*, const M4*);   // out-of-line copy of operator=
struct M4 {
    F32 m[4][4];
    M4() {}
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
        fn_8000FBA0(this, &t);
    }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Rot33 : Mtx33 {
    void Set(const M4& o)
    {
        m[0] = o.m[0][0]; m[1] = o.m[0][1]; m[2] = o.m[0][2];
        m[3] = o.m[1][0]; m[4] = o.m[1][1]; m[5] = o.m[1][2];
        m[6] = o.m[2][0]; m[7] = o.m[2][1]; m[8] = o.m[2][2];
    }
};
struct Aabb {
    Vec3f lo, hi;
    Aabb() {}
    Aabb(const Aabb& o) { lo = o.lo; hi = o.hi; }
    Aabb& operator=(const Aabb& o) { lo = o.lo; hi = o.hi; return *this; }
    void Set(const Vec3f& a, const Vec3f& b) { lo = a; hi = b; }
};
struct Shape {
    S32 kind;
    Aabb box;
    F32 radius;
    void SetBox(const Aabb& b)
    {
        box.Set(b.lo, b.hi);
        radius = box.hi.Length();
        Shape unused;   // no code, only its stack slot remains
    }
};
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
// Returns the difference by value through a temporary, like operator+= of math/vec.h.
static inline Vec3f operator-=(Vec3f& a, const Vec3f& b) { Vec3f t = a - b; a = t; return t; }
// Scene node; its model holds the bind matrix and the bounds.
struct Model { M4 bind; char pad40[0xd0 - 0x40]; Aabb box; Aabb Bounds() const { return box; } };
struct Node { M4 mtx; char pad40[0xd8 - 0x40]; GP(Model) model; };

struct Part {
    S32 id;
    Shape shape;
    char pad24[8];
    Rot33 rot;
    Vec3f pos;
    // Frame of the node, moved to the centre of the part.
    void SetFrame(const M4& m, const Vec3f& c)
    {
        rot.Set(m);
        pos = m.Pos();
        pos += c * rot;
    }
};
struct Table { char pad0[8]; GP(Part) parts; U32 n; };
struct Scene { char pad0[0x10]; M4 view; };
struct Obj {
    char pad0[0x80];
    GP(Scene) scene;
    char pad84[0x160 - 0x84];
    GP(Table) table;
    GP(GP(Node)) nodes;
    GP(Vec3f) centers;
    S32 f16c;
    U32 count;
};
// Adds a node: its bounds become a centred box, its frame the bind pose in the scene.
extern "C" int fn_8025155C(Obj* o, Node* node, const Aabb* b)
{
    if (!o->table || o->count >= o->table->n) return 0;
    Aabb box;
    if (b) box = *b;
    else box = node->model->Bounds();
    Vec3f c = (box.lo + box.hi) * 0.5f;
    box.hi -= c;
    box.lo = -box.hi;
    Part& p = o->table->parts[o->count];
    p.shape.SetBox(box);
    M4 m;
    m.Mul(node->model->bind, node->mtx);
    m.Mul(m, o->scene->view);
    p.SetFrame(m, c);
    o->nodes[o->count] = node;
    o->centers[o->count] = c;
    o->count++;
    return 1;
}
