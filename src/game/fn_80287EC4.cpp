#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
// ppcdiff-run: PPC_SEEDSTUB=1 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
// ppcdiff-run: PPC_CMPVALS=1 PPC_ARGS=a3=0xffff PPC_POKE=0x803D6EDC=3,0x803D6ED8=0x91400000,0x91400000=0x91401000,0x91400004=0x91402000,0x91400008=0x91403000,0x91401002=0x0000,0x91402001=0x0100,0x91403001=0x0200
#include "math/vec.h"
struct M4 {
    F32 m[4][4];
    Vec3f Transform(const Vec3f& v) const
    {
        return Vec3f(v.x * m[0][0] + v.y * m[1][0] + v.z * m[2][0] + m[3][0],
                     v.x * m[0][1] + v.y * m[1][1] + v.z * m[2][1] + m[3][1],
                     v.x * m[0][2] + v.y * m[1][2] + v.z * m[2][2] + m[3][2]);
    }
};
static inline Vec3f Copy(const Vec3f& v) { return Vec3f(v.x, v.y, v.z); }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline Vec3f Cross(const Vec3f& a, const Vec3f& b)
{
    Vec3f r;
    float x = Y(a) * Z(b) - Y(b) * Z(a);
    Self(r).Set(x, b.x * a.z - a.x * b.z, a.x * b.y - b.x * a.y);
    return r;
}
static inline void AtLeast(Vec3f& v, float k)
{
    if (!(v.x >= k)) v.x = k;
    if (!(v.y >= k)) v.y = k;
    if (!(v.z >= k)) v.z = k;
}
static inline float Abs(float x) { return __builtin_fabsf(x); }
static inline bool Near(float a, float b, float e) { return Abs(a - b) < e; }
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
// Force fields. Every kind has its own data after the common head.
struct Field {
    U8 b0;
    U8 kind;
    U16 mask;
    S32 id;
    GP(void) owner;
};
struct Drag : Field {            // 0
    char padc[0xc];
    Vec3f pos;
    char pad24[0x24];
    Vec3f force;
    char pad54[4];
    U8 flags;
    Vec3f Pos() const { return Copy(pos); }
    Vec3f Force() const { return Copy(force); }
};
struct Wind : Field {            // 1
    char padc[0xc];
    Vec3f vel;
    Vec3f Vel() const { return Copy(vel); }
};
struct Vortex : Field {          // 2 and 6
    char padc[0xc];
    Vec3f pos;
    F32 ring, width;
    char pad2c[8];
    F32 force;
};
struct Blast : Field {           // 3
    char padc[0x3c];
    Vec3f pos, dir;
    F32 force, radiusSq, f68, delay;
    char pad70[0xc];
    U8 flags;
    Vec3f Pos() const { return Copy(pos); }
    Vec3f Dir() const { return Copy(dir); }
};
struct Lift : Field {            // 4
    Vec3f pos;
    F32 height;
    char pad1c[8];
    F32 radiusSq;
    Vec3f Pos() const { return Copy(pos); }
};
struct Ball : Field {            // 5
    char padc[0x10];
    Vec3f pos;
    F32 radius, radiusSq;
    Vec3f Pos() const { return Copy(pos); }
};
struct Slow : Field {            // 7
    char padc[0xc];
    Vec3f pos;
    char pad24[0x18];
    F32 base, scale, radius, radiusSq;
    Vec3f Pos() const { return Copy(pos); }
};
struct Frame { char pad[0xc]; M4 m; };
struct Warp : Field {            // 8
    char padc[0xc];
    Vec3f pos;
    char pad24[0x24];
    F32 radius, radiusSq;
    char pad50[8];
    GP(Frame) frame;
    Vec3f Pos() const { return Copy(pos); }
};
struct FieldMgr {
    char pad[0x2c];
    GP(GP(Field)) items;
    S32 count;
    Field* Get(int i) { return items[i]; }
    int Count() const { return count; }
};
struct Clock { F32 dt; char pad[0x1c]; };
extern "C" {
extern Vec3f lbl_803D6148;       // up
extern Clock lbl_803D5278;
extern FieldMgr lbl_803D6EAC;
}
// Applies every field whose mask matches to the velocity `vel` (or the position `pos`).
extern "C" void fn_80287EC4(Vec3f* pos, Vec3f* vel, int mask)
{
    Vec3f p = *pos;
    float dt = lbl_803D5278.dt;
    for (int i = 0; i < lbl_803D6EAC.Count(); i++) {
        Field* f = lbl_803D6EAC.Get(i);
        if (!(f->mask & mask)) continue;
        Vec3f d;
        float r, k;
        switch (f->kind) {
        case 0: {
            Drag* n = (Drag*)f;
            d = p - n->Pos();
            r = d.Length();
            if (n->flags & 1) {
                Vec3f s = n->Force() * (1.0f / r);
                AtLeast(s, -0.9f);
                d = d * s;
            } else
                d = n->Force() * (1.0f / r);
            *vel += d;
            break;
        }
        case 1: {
            Wind* n = (Wind*)f;
            *vel += n->Vel() * dt;
            break;
        }
        case 2: {
            Vortex* n = (Vortex*)f;
            d.Set(p.x - n->pos.x, 0.0f, Z(p) - n->pos.z);
            r = d.Length();
            if (!(__builtin_fabsf(n->ring - r) >= n->width)) {
                Vec3f c;
                c = Cross(d, lbl_803D6148);
                k = 1.0f / c.Length();
                c *= k;
                k = n->force * (n->width - r) / n->width;
                c *= k;
                *vel += c * dt;
            }
            break;
        }
        case 3: {
            Blast* n = (Blast*)f;
            if (n->delay != 0.0f) break;
            d = p - n->Pos();
            r = LenSq(d);
            if (!(r >= n->radiusSq)) {
                if (n->flags & 8) k = 1.0f;
                else {
                    k = n->force / fn_8018CF54(r);
                    k = k * dt;
                }
                *vel += n->Dir() * k;
            }
            break;
        }
        case 4: {
            Lift* n = (Lift*)f;
            if (!(Y(p) <= Y(n->pos)) && !(Y(p) >= Y(n->pos) + n->height)) {
                Vec3f e = p - n->Pos();
                if (!(e.x * e.x + e.z * e.z >= n->radiusSq)) vel->y += n->height * dt;
            }
            break;
        }
        case 5: {
            Ball* n = (Ball*)f;
            d = p - n->Pos();
            r = LenSq(d);
            if (!(r >= n->radiusSq)) {
                if (Near(r, 0.0f, 1e-7f)) break;
                k = n->radius / fn_8018CF54(r);
                *pos = n->Pos() + d * k;
            }
            break;
        }
        case 6: {
            Vortex* n = (Vortex*)f;
            d.x = p.x - n->pos.x;
            d.y = Y(p) - n->pos.y;
            r = __builtin_fabsf(n->ring - fn_8018CF54(d.x * d.x + d.y * d.y));
            if (!(r >= n->width)) vel->z += n->force * (n->width - r) / n->width;
            break;
        }
        case 7: {
            Slow* n = (Slow*)f;
            d = p - n->Pos();
            r = LenSq(p);
            if (!(r >= n->radiusSq)) *vel *= fn_8018CF54(r) / n->radius * n->scale + n->base;
            break;
        }
        case 8: {
            Warp* n = (Warp*)f;
            d = p - n->Pos();
            r = LenSq(d);
            if (!(r >= n->radiusSq)) {
                Vec3f q;
                q = n->frame->m.Transform(*vel);
                r = fn_8018CF54(r) / n->radius;
                *vel = q + (*vel - q) * r;
            }
            break;
        }
        }
    }
}
