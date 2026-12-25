#include "port/types.h"
// ppcdiff-plain: off random item count (unsigned, up to 2^32) never finishes inside the step limit; the steered run walks two items with random matrices
// ppcdiff-run: PPC_POKE=a1+0x160=0x91300000,0x9130000c=2,a1+0x164=0x91310000,0x91310000=0x91320000,0x91310004=0x91320000,0x913200d8=0x91330000,0x91300008=0x91340000,a1+0x80=0x91350000,a1+0x168=0x91360000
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
// Scene node; its model holds the bind matrix and the bounds.
struct Model { M4 bind; char pad40[0xd0 - 0x40]; Vec3f lo, hi; };
struct Node { M4 mtx; char pad40[0xd8 - 0x40]; GP(Model) model; };
struct Shape { S32 kind; Vec3f lo, hi; F32 radius; };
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
struct Table { char pad0[8]; GP(Part) parts; U32 n; Part& At(unsigned i) { return parts[i]; } };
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
// Refreshes the frames of all parts from their nodes.
extern "C" void fn_80251F14(Obj* o)
{
    if (!o->table) return;
    for (unsigned i = 0; i < o->table->n; i++) {
        M4 m;
        m.Mul(o->nodes[i]->model->bind, o->nodes[i]->mtx);
        m.Mul(m, o->scene->view);
        o->table->At(i).SetFrame(m, o->centers[i]);
    }
}
