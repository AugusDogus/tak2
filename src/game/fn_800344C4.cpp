#include "port/types.h"
#include "math/vec.h"
struct M4;
extern "C" M4* Mtx44_Copy(M4*, const M4*);   // out-of-line copy of operator=
extern "C" float sinf(float x);   // sinf
extern "C" float cosf(float x);   // cosf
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
    void SetRotY(float a)
    {
        float s = sinf(a), c = cosf(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetIdentity()
    {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetPos(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[3][0] = x;
        m[3][1] = y;
        m[3][2] = z;
    }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
};
struct TypeId { U32 value, mask; };
struct Object {
    U32 type;
    char p4[0x34 - 0x4];
    Vec3f pos;          // +0x34
    F32 rot[9];         // +0x40
    char p64[0x80 - 0x64];
    GP(void) model;     // +0x80
    char p84[0x2a0 - 0x84];
    Vec3f angles;       // +0x2a0
    char p2ac[0x2c4 - 0x2ac];
    Vec3f scale;        // +0x2c4
    int Is(const TypeId* t) const { return (type & t->mask) == t->value; }
};
struct Def {
    char p0[0x4c];
    U32 flags;          // +0x4c: 0x400000 fixed origin, 0x800000 fixed yaw
    char p50[0xac - 0x50];
    Vec3f origin;       // +0xac
    F32 yaw;            // +0xb8
    M4 base;            // +0xbc
};
struct Rot {
    F32 x, y, z, w;
    float Y() const { return y; }
};
struct Command {
    char p0[0x8];
    GP(Def) def;        // +0x08
    char pc[0x28 - 0xc];
    GP(Object) obj;     // +0x28
    char p2c[0x68 - 0x2c];
    Vec3f pos;          // +0x68
    Rot rot;            // +0x74
    Vec3f scale;        // +0x84
    Vec3f pos0;         // +0x90
    Rot rot0;           // +0x9c
    Vec3f ang0;         // +0xac
    F32 fb8;
    char pbc[0x130 - 0xbc];
    U32 flags;          // +0x130
};
extern "C" {
extern F32 lbl_80406F68;               // pi
extern TypeId kClass_Simple[], kClass_Avatar[];   // {id, mask} object type tests
extern GP(char) lbl_80404E74;
int fn_80038374(Command*, int, int, int);   // read next token of the given kind
Object* fn_80038F14(Command*);           // command: name an object
int fn_80038620(Command*);
void fn_800386BC(Command*, Vec3f*);      // set rotation from angles
int fn_80038530(Command*);
int fn_8003A998(Command*);
int fn_8003A27C(Command*);
int fn_8003A328(Command*);
int AnimationTable__BindAnimation(void*, void*, int);
int Matrix3__ToEulerAngles(void*, Vec3f*);         // matrix -> Euler angles
void fn_8020FA64(Rot*, M4*);             // angles -> matrix
float atan2f(float, float);         // atan2f
}

static inline float Atan2(float y, float x) {
    if (x == 0.0f) {
        if (y == 0.0f) return 0.0f;
        if (y > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(y, x);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline Vec3f Neg(const Vec3f& v) { return Vec3f(-v.x, -v.y, -v.z); }

// Command type 2 body: name the object, take its transform as the start pose (saved to pos0,
// rot0, ang0), and, for objects with a fixed origin or yaw, bake the definition's base matrix
// from that pose.
extern "C" int fn_800344C4(Command* p) {
    if (!fn_80038374(p, 0xd, -1, -1)) return 0;
    p->obj = fn_80038F14(p);
    if (!p->obj) return 0;
    if (lbl_80404E74) AnimationTable__BindAnimation(lbl_80404E74, p->obj->model, 1);
    if (!fn_80038620(p)) return 0;
    PORT_TEMP0(Vec3f, ang);
    p->pos = p->obj->pos;
    if (p->obj->Is(kClass_Simple)) {
        ang = p->obj->angles;
        p->scale = p->obj->scale;
    } else {
        Matrix3__ToEulerAngles(p->obj->rot, &ang);
        p->scale.Set(1.0f, 1.0f, 1.0f);
    }
    fn_800386BC(p, &ang);
    p->pos0 = p->pos;
    p->rot0 = p->rot;
    p->ang0 = ang;
    if (p->obj->Is(kClass_Avatar) && (p->def->flags & 0xc00000)) {
        fn_80038530(p);
        fn_8003A998(p);
        fn_8003A27C(p);
        fn_80038530(p);
        fn_8003A998(p);
        fn_8003A328(p);
        float yaw = p->rot.Y();
        if (p->flags & 8) {
            PORT_TEMP0(M4, t);
            fn_8020FA64(&p->rot, &t);
            yaw = Yaw(t.Fwd());
        }
        PORT_TEMP0(M4, toOrigin);
        PORT_TEMP0(M4, place);
        PORT_TEMP0(M4, turn);
        toOrigin.SetIdentity();
        place.SetIdentity();
        turn.SetIdentity();
        if (p->def->flags & 0x400000) {
            toOrigin.SetPos(Neg(p->pos));
            place.SetPos(p->def->origin);
        }
        if (p->def->flags & 0x800000) turn.SetRotY(p->def->yaw - yaw);
        p->def->base = toOrigin;
        p->def->base.Mul(p->def->base, turn);
        p->def->base.Mul(p->def->base, place);
    }
    p->fb8 = 1.0f;
    return fn_80038530(p);
}
