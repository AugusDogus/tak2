// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0 PPC_RETF=fn_801CDFCC=0.25
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=3,0x9220000c=0x92300000 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=2 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=3,0x9220000c=0x92300000,0x9220006c=0,0x9220003c=0x92400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x3f800000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x40000000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0xa0=0x92100000,0x92100000=0x92200000,0x92200008=1,0x9220000c=0x92300000,0x92300028=0x3f000000,0x9230002c=0x40000000,0x92300030=0x40400000,a1+0x34=0x3f800000,a1+0x38=0x40000000,a1+0x3c=0x40400000,0x9220006c=0x3f800000,0x9220003c=0x92400000
// ppcdiff-run: PPC_ARGS=a2=0
#include "port/types.h"
#include "math/vec.h"
struct Point { char p0[0x28]; Vec3f pos; };                                  // 0x34 bytes
struct Seg { S32 f0; U32 flags; char p8[0x10]; Vec3f start; Vec3f vel; char p30[0x24]; F32 invLen; char p58[0x14]; };   // 0x6c bytes
struct Path {
    char p0[8]; S32 n; GP(Point) pts; char p10[0x2c]; GP(Seg) segs; char p40[0x2c]; F32 step;
    // Velocity along segment i: the stored one when the time step is unusable.
    Vec3f Vel(int i)
    {
        if (IsZero(step, 1.0f)) return segs[i].vel;
        float inv = 1.0f / step;
        return (pts[i].pos - segs[i].start).Ref() * inv;
    }
    const Vec3f& PosAt(int i) { return pts[i].pos; }
};
struct PathRef { GP(Path) path; };
struct Actor {
    char pad0[0x34]; Vec3f pos; char pad40[0x60]; GP(PathRef) path; char pada4[0x364]; S32 id;
    const Vec3f& Pos() const { return pos; }
};
extern "C" {
extern S32 lbl_80405F88;                 // random seed
extern F32 lbl_80406F68;                 // pi
void fn_8009BF00(Vec3f*, const Vec3f&, int, int, float);   // drop a pickup
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in a range
float fn_8018C24C(float, float);         // atan2f
float fn_8018D424(float);                // sinf
float fn_8018D25C(float);                // cosf
}
struct M33 : Mtx33 {
    M33() {}
    void SetIdentity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
    void SetRotY(float a) {
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        m[0] = c; m[1] = 0.0f; m[2] = -s;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = s; m[7] = 0.0f; m[8] = c;
    }
};
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        else if (x > 0.0f) return lbl_80406F68 * 0.5f;
        else return -lbl_80406F68 * 0.5f;
    }
    else return fn_8018C24C(x, z);
}
static inline Vec3f& Self(Vec3f& v) { return v; }
static inline float LenSq(const Vec3f& v) { Vec3f t = v * v; return t.Ref().x + t.Ref().y + t.Ref().z; }
static inline void NormFast(Vec3f& r) { float l = fn_8018CF54(LenSq(r)); r *= 1.0f / l; }
#define RANDOM(lo, hi) fn_801CDFCC(&lbl_80405F88, lo, hi)
// Moves a coordinate 0.5..1.5 to the side given by sign.
static inline float Scatter(const F32& c, float sign) { float v = c; return v + RANDOM(0.5f, 1.5f) * sign; }
static inline float ScatterV(float v, float sign) { return v + RANDOM(0.5f, 1.5f) * sign; }
// Drops n pickups of a random kind from the actor. With a path each starts at the path's last point and flies along
// the direction from the actor to it, turned by a random 2..4 radians about y, at a random speed 2..3; otherwise it
// starts 0.5..1.5 off the actor's position on x and z, one unit below it, with a random velocity.
extern "C" void fn_8008FAFC(Actor* s, int n)
{
    for (int i = 0; i < n; i++) {
        Vec3f dir, p;
        float sign = 1.0f;
        M33 rot;
        rot.SetIdentity();
        if (s->path != 0) {
            Path* path = s->path->path;
            dir = path->Vel(path->n - 1);
            p = path->PosAt(path->n - 1);
            dir = p - s->pos;
            NormFast(dir);
            float yaw = Atan2(dir.x, Self(dir).z);
            yaw += RANDOM(2.0f, 4.0f);
            rot.SetRotY(yaw);
            dir = dir * rot;
            dir *= RANDOM(2.0f, 3.0f);
        } else {
            float dx = RANDOM(-4.0f, 4.0f);
            float dy = RANDOM(1.0f, 5.0f);
            float dz = RANDOM(-4.0f, 4.0f);
            Self(dir).Set(dx, dy, dz);
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            float x = Scatter(s->pos.x, sign); p.x = x;
            if (!(RANDOM(0.0f, 1.0f) >= 0.5f)) sign = -1.0f;
            p.z = ScatterV(s->Pos().z, sign);
            p.y = s->Pos().y - 1.0f;
        }
        fn_8009BF00(&p, dir, s->id, -1, 10.0f);
    }
}
