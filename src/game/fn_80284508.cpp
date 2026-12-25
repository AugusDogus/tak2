#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct M4;
struct M33;
extern "C" {
extern F32 lbl_80406F68;                 // pi
extern F32 lbl_80406F6C;                 // 2 * pi
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
M4* fn_8000FBA0(M4*, const M4*);         // out-of-line copy of M4::operator=
void fn_8020D0D8(M33*, Vec3f*);          // matrix -> Euler angles
}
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
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = c; m[1][2] = s; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = -s; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = s; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = -s; m[1][1] = c; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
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
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0][0] = c; m[0][1] = 0.0f; m[0][2] = -s; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = s; m[2][1] = 0.0f; m[2][2] = c; m[2][3] = 0.0f;
        m[3][0] = 0.0f; m[3][1] = 0.0f; m[3][2] = 0.0f; m[3][3] = 1.0f;
    }
    void SetTranslation(const Vec3f& p)
    {
        float x = p.x, y = p.y, z = p.z;
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f; m[0][3] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f; m[1][3] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f; m[2][3] = 0.0f;
        m[3][0] = x; m[3][1] = y; m[3][2] = z; m[3][3] = 1.0f;
    }
    // *this = *this * translate(p)
    void PostTranslate(const Vec3f& p)
    {
        PORT_TEMP0(M4, t);
        t.SetTranslation(p);
        Mul(*this, t);
    }
    M4 operator*(const M4& b) const
    {
        PORT_TEMP0(M4, r);
        r.Mul(*this, b);
        return r;
    }
    // rotation by Euler angles: Z * (X * Y)
    void SetEuler(const Vec3f& a)
    {
        PORT_TEMP0(M4, tx);
        M4& x = tx;
        PORT_TEMP0(M4, y);
        PORT_TEMP0(M4, z);
        PORT_TEMP0(M4, t);
        x.SetRotX(a.x);
        y.SetRotY(a.y);
        z.SetRotZ(a.z);
        t.Mul(x, y);
        Mul(z, t);
    }
    Vec3f Fwd() const { return Vec3f(m[2][0], m[2][1], m[2][2]); }
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
struct M33 {
    F32 m[9];
    M33() {}
    M33& operator=(const M33& b)
    {
        m[0] = b.m[0]; m[1] = b.m[1]; m[2] = b.m[2];
        m[3] = b.m[3]; m[4] = b.m[4]; m[5] = b.m[5];
        m[6] = b.m[6]; m[7] = b.m[7]; m[8] = b.m[8];
        return *this;
    }
    void Set(const M4& a)
    {
        m[0] = a.m[0][0]; m[1] = a.m[0][1]; m[2] = a.m[0][2];
        m[3] = a.m[1][0]; m[4] = a.m[1][1]; m[5] = a.m[1][2];
        m[6] = a.m[2][0]; m[7] = a.m[2][1]; m[8] = a.m[2][2];
    }
    void SetRotX(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = c; m[5] = s;
        m[6] = 0.0f; m[7] = -s; m[8] = c;
    }
    void SetRotY(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
    void SetRotZ(float a)
    {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = s; m[2] = 0.0f;
        m[3] = -s; m[4] = c; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    // *this = *this * r
    void Mul(const M33& r)
    {
        PORT_TEMP0(M33, t);
        t.m[0] = m[0] * r.m[0] + m[1] * r.m[3] + m[2] * r.m[6];
        t.m[1] = m[0] * r.m[1] + m[1] * r.m[4] + m[2] * r.m[7];
        t.m[2] = m[0] * r.m[2] + m[1] * r.m[5] + m[2] * r.m[8];
        t.m[3] = m[3] * r.m[0] + m[4] * r.m[3] + m[5] * r.m[6];
        t.m[4] = m[3] * r.m[1] + m[4] * r.m[4] + m[5] * r.m[7];
        t.m[5] = m[3] * r.m[2] + m[4] * r.m[5] + m[5] * r.m[8];
        t.m[6] = m[6] * r.m[0] + m[7] * r.m[3] + m[8] * r.m[6];
        t.m[7] = m[6] * r.m[1] + m[7] * r.m[4] + m[8] * r.m[7];
        t.m[8] = m[6] * r.m[2] + m[7] * r.m[5] + m[8] * r.m[8];
        *this = t;
    }
    M33& Ref() { return *this; }   // writes the rotation through a pointer, as the original does
    // *this = *this * rotation about Y / Z
    void RotateY(float a)
    {
        M33 t;
        t.Ref().SetRotY(a);
        Mul(t);
    }
    void RotateZ(float a)
    {
        M33 t;
        t.Ref().SetRotZ(a);
        Mul(t);
    }
};
// Angle made safe (out of +-1000 -> 0) and wrapped into [-pi, pi].
static inline float WrapPi(float a)
{
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline Vec3f Sub(const Vec3f& v, float r) { return Vec3f(v.x - r, v.y - r, v.z - r); }
static inline Vec3f Add(const Vec3f& v, float r) { return Vec3f(v.x + r, v.y + r, v.z + r); }
struct Inst;
struct Sphere { S32 pad; Vec3f c; F32 r; };
struct LodSet { GP(Sphere) s0; GP(Sphere) s1; union { GP(Sphere) s2; F32 d0; }; F32 d1; };
struct Bounder { virtual void v0(); virtual void v1(); virtual void v2(); virtual void Update(Inst* i); };
struct Inst {
    U8 b0, flags; U16 h2; char pad4[0xc]; M4 m; Vec3f center; F32 radius; Vec3f lo; Vec3f hi;
    union { GP(Bounder) bounder; GP(Sphere) sphere; GP(LodSet) lods; };
    Sphere* Lod(float d)
    {
        if (!(h2 & 4)) return sphere;
        if (!(d >= lods->d0)) return lods->s0;
        if (!(d >= lods->d1)) return lods->s1;
        return lods->s2;
    }
    void Bounds()
    {
        if (flags & 0x20) {
            bounder->Update(this);
        } else {
            Sphere* s = Lod(0.0f);
            if (s) {
                center = m.Transform(s->c);
                lo = Sub(center, radius);
                hi = Add(center, radius);
            }
        }
    }
};
struct Ent { char pad[8]; Inst inst; };
// Attached scene object: slots 17 and 20 are called after its transform changed.
struct ObjBase {
    char pad[0x30];
    VS8(a) VS8(b) VS1(c) virtual void Moved(); VS2(d) virtual void Changed();
};
struct Obj : ObjBase { Vec3f pos; M33 rot; };
struct Bone { M4 world; char pad[0x9e]; U8 joint; };
struct Actor { char pad[0x80]; GP(Inst) inst; };
struct Slot {
    U32 id; GP(Slot) next; GP(Actor) owner; F32 life; Vec3f pos; Vec3f local; Vec3f ang; GP(Bone) bone; U16 flags; Vec3f dir; F32 len;
    union { GP(Ent) ent; GP(Obj) obj; };
};
struct Clock { F32 dt; F32 f4, f8; };
extern "C" {
extern GP(Slot) lbl_803D61F4[];           // attachments in use
extern Clock lbl_803D5278;
void fn_8028734C(Slot*);                 // remove an expired attachment
Vec3f fn_8023BF5C(Actor*, int);          // joint position in the world
}
// Per-frame update of every attachment (objects parented to a bone of an actor): expires timed ones, computes
// the bone's world matrix and the attachment position; kind 1 composes local Euler rotation and offset into the
// object's matrix and refreshes its bounds, kind 8 copies (or re-normalises through Euler angles) the bone
// rotation into the object and repositions it.
extern "C" void fn_80284508(void)
{
    if (!lbl_803D61F4[0]) return;
    float dt = lbl_803D5278.dt;
    Slot* n = lbl_803D61F4[0];
    while (n) {
        Slot* s = n;
        n = n->next;
        if (s->life != 0.0f) {
            s->life -= dt;
            if (!(s->life > 0.0f)) {
                fn_8028734C(s);
                continue;
            }
        }
        if (s->flags & 0x10) continue;
        PORT_TEMP0(M4, r);
        PORT_TEMP0(M4, w);
        w.Mul(s->bone->world, s->owner->inst->m);
        s->pos = w.Transform(s->local);
        if (s->flags & 0x20) {
            s->dir = w.Fwd();
            s->dir.Normalize();
            s->dir *= s->len;
        }
        PORT_TEMP0(M33, rot);
        PORT_TEMP0(Vec3f, ang);
        switch (s->flags & 0xf) {
        case 1: {
            r.SetEuler(s->ang);
            r.PostTranslate(s->local);
            s->ent->inst.m = r * w;
            s->ent->inst.Bounds();
            break;
        }
        case 8: {
            rot.Set(w);
            if (s->flags & 0x80) {
                fn_8020D0D8(&rot, &ang);
                ang.Set(WrapPi(ang.x), WrapPi(ang.y), WrapPi(ang.z));
                s->obj->rot.SetRotX(ang.x);
                s->obj->rot.RotateY(ang.y);
                s->obj->rot.RotateZ(ang.z);
            } else {
                s->obj->rot = rot;
            }
            s->obj->pos = fn_8023BF5C(s->owner, s->bone->joint);
            if (s->flags & 0x40) {
                s->obj->Changed();
                s->obj->Moved();
            }
            break;
        }
        }
    }
}
// ppcdiff-run: PPC_POKE=0x803D61F4=0
// ppcdiff-plain: off random list links never terminate; the steered runs use a two-node list
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=2162688,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=524288,0x91100138=8912896,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=13107200,0x91100138=4718592,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=1048576,0x91100138=131072,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=11010048,0x91100138=8454144,0x9110000c=0,0x9110010c=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=524288,0x9110000c=0x3f800000,0x9110010c=0x3c23d70a,0x803D5278=0x3ca3d70a
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=524288,0x9110000c=0x3c23d70a,0x9110010c=0x3f800000,0x803D5278=0x3ca3d70a
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0x00200000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0,0x91200080=0
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=0,0x91200080=0x91300000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0x3f800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0x3f800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0xbf800000
// ppcdiff-run: PPC_POKE=0x803D61F4=0x91100000,0x91100004=0x91100100,0x91100104=0,0x91100038=65536,0x91100138=65536,0x9110000c=0,0x9110010c=0,0x9110004c=0x91200000,0x9110014c=0x91200000,0x91200008=4,0x91200080=0x91300000,0x91300008=0xbf800000,0x9130000c=0xbf800000,0x91300008=0
