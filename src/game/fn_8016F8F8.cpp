// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0 PPC_RET=fn_802AF10C=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1,a2+0=0x7fc00000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0,a2+4=0x7f800000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=0,a2+8=0xff800000,0x92630030=0x7f800000 PPC_RET=fn_802AF10C=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000,a2=0x92510000 PPC_AFTER=fn_802AF10C:a2+0=0x92600000 PPC_POKE=a1+0=0x92610000,0x92610080=0x92620000,0x926000d8=0x92630000,a1+0xa08=1,a2+0=0x7f800000,a2+4=0x7fc00000,a2+8=0x7fc00000,0x92630038=0x7fc00000 PPC_RET=fn_802AF10C=0
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
struct M4;
struct Node;
struct NodeTable;
extern "C" {
int fn_802AF10C(NodeTable*, GP(Node)* out, const char* name);   // out a2=1   find a node by name
void fn_802AF940(Node*, int);
void fn_802AD2A8(Node*);                 // node transform changed
float fn_8018D424(float x);              // sinf
float fn_8018D25C(float x);              // cosf
int fn_8000FBA0(M4*, const M4*);         // out a1=16 in a2=16   out-of-line copy of operator=
}
static inline Vec3f operator-(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }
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
        fn_8000FBA0(this, &t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetTranslate(float x, float y, float z)
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a), c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    void SetFwd(const Vec3f& v) { m[2][0] = v.x; m[2][1] = v.y; m[2][2] = v.z; }
    Vec3f Pos() const { return Vec3f(m[3][0], m[3][1], m[3][2]); }
};
struct Node {
    char pad0[0x40];
    M4 mtx;                              // +0x40
    char pad80[0xd8 - 0x80];
    GP(M4) rest;                         // +0xd8
};
struct Model { char pad0[2]; U16 flags; char pad4[8]; GP(NodeTable) nodes; };
struct Player { char pad0[0x80]; GP(Model) model; };
struct Ride {
    GP(Player) player;
    char pad4[0xa08 - 4];
    S32 flipped;                         // +0xa08
};
// Board/sled model: rebuild the local matrix of its main node as T(-pivot) * RotY * RotZ * RotX * T(pivot), pivot =
// the node's rest offset at half a unit height; mirrored (and flagged) when the rider is goofy-footed (+0xa08).
extern "C" void fn_8016F8F8(Ride* s, const Vec3f& ang)
{
    PORT_TEMP0(GP(Node), node);
    PORT_TEMP0(M4, r);
    if (!fn_802AF10C(s->player->model->nodes, &node, "main"))
        fn_802AF10C(s->player->model->nodes, &node, "jujujuniorsnowb");
    fn_802AF940(node, 0);
    Vec3f t = node->rest->Pos();
    M4& m = node->mtx;
    m.SetTranslate(t.x, 0.5f, t.z);
    r.SetIdentity();
    r.SetRotX(ang.x);
    m = r * m;
    r.SetRotZ(ang.z);
    m = r * m;
    r.SetRotY(ang.y);
    m = r * m;
    if (s->flipped) {
        Vec3f f; f = m.Fwd();
        m.SetFwd(-f);
        s->player->model->flags |= 2;
    } else {
        s->player->model->flags &= ~2;
    }
    r.SetTranslate(-t.x, -0.5f, -t.z);
    m = r * m;
    fn_802AD2A8(node);
}
