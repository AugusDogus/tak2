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
extern "C" {
extern S32 lbl_80405F88;                 // random number state
extern F32 lbl_80406F68;                 // pi
float fn_801CDFCC(S32* seed, float lo, float hi);   // random float in [lo, hi)
float fn_8018C24C(float, float);         // atan2
float fn_8018D424(float);                // sin
float fn_8018D25C(float);                // cos
void fn_8009BF00(Vec3f* pos, Vec3f* vel, U32 owner, int, float life);   // in a1=3 a2=3
void fn_801C0974(const char*, int);       // play a sound by name
}
// Simulated chain: one node per point, one body per point with the previous position and the velocity.
struct ChainNode { char p0[0x28]; Vec3f pos; };
struct ChainBody { char p0[0x18]; Vec3f prev; Vec3f vel; char p30[0x6c - 0x30]; };
struct Chain {
    char p0[8];
    S32 count;
    GP(ChainNode) nodes;
    char p10[0x3c - 0x10];
    GP(ChainBody) bodies;
    char p40[0x6c - 0x40];
    F32 step;                            // time of the last simulation step
    Vec3f Velocity(int i) const
    {
        if (IsZero(step, 1.0f)) return bodies[i].vel;
        float inv = 1.0f / step;
        return (nodes[i].pos - bodies[i].prev).Ref() * inv;
    }
    const Vec3f& Pos(int i) const { return nodes[i].pos; }
};
struct ChainModel { GP(Chain) chain; };
struct Plant {
    char p0[0x34];
    Vec3f pos;
    char p40[0xa0 - 0x40];
    GP(ChainModel) model;
    char pa4[0x408 - 0xa4];
    U32 owner;
};
struct M33 {
    F32 m[9];
    void SetIdentity()
    {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};
static inline void SetRotY(M33& r, float a)
{
    float s = fn_8018D424(a);
    float c = fn_8018D25C(a);
    r.m[0] = c; r.m[1] = 0.0f; r.m[2] = -s;
    r.m[3] = 0.0f; r.m[4] = 1.0f; r.m[5] = 0.0f;
    r.m[6] = s; r.m[7] = 0.0f; r.m[8] = c;
}
static inline Vec3f operator*(const Vec3f& v, const M33& M)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[3] + v.z * M.m[6],
                 v.x * M.m[1] + v.y * M.m[4] + v.z * M.m[7],
                 v.x * M.m[2] + v.y * M.m[5] + v.z * M.m[8]);
}
static inline float Sum(const Vec3f& v) { return v.Sum(); }
static inline float Len(const Vec3f& v) { return fn_8018CF54(Sum((v * v).Ref())); }
static inline void NormFast(Vec3f& r) { float l = Len(r); r *= 1.0f / l; }
#define RND(lo, hi) fn_801CDFCC(&lbl_80405F88, (lo), (hi))

static inline float X(const Vec3f& v) { return v.x; }
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline float Jitter(float c, float side) { return c + RND(0.5f, 1.5f) * side; }
// Spawn n feather puffs for the plant p. With a chain model each starts at the chain's last point and flies
// along the direction from the plant to it, turned by a random 2..4 radians about y, at a random speed 2..3;
// otherwise it starts in a box around and just below p with a random velocity.
extern "C" void fn_8009F410(Plant* p, int n)
{
    fn_801C0974("plant_feathers", 0);
    for (int i = 0; i < n; i++) {
        PORT_TEMP0(Vec3f, dir);
        PORT_TEMP0(Vec3f, pos);
        float side = 1.0f;
        M33 m;
        m.SetIdentity();
        if (p->model) {
            Chain* c = p->model->chain;
            dir = c->Velocity(c->count - 1);
            pos = c->Pos(c->count - 1);
            dir = pos - p->pos;
            NormFast(dir);
            const Vec3f& d = dir;
            float x = d.x, z = d.z;
            float ang;
            if (z == 0.0f) {
                if (x == 0.0f)
                    ang = 0.0f;
                else if (!(x <= 0.0f))
                    ang = lbl_80406F68 * 0.5f;
                else
                    ang = -lbl_80406F68 * 0.5f;
            } else {
                ang = fn_8018C24C(x, z);
            }
            ang += RND(2.0f, 4.0f);
            SetRotY(m, ang);
            dir = dir * m;
            dir *= RND(2.0f, 3.0f);
        } else {
            dir.Set(RND(-4.0f, 4.0f), RND(1.0f, 5.0f), RND(-4.0f, 4.0f));
            if (!(RND(0.0f, 1.0f) >= 0.5f)) side = -1.0f;
            pos.x = Jitter(X(p->pos), side);
            if (!(RND(0.0f, 1.0f) >= 0.5f)) side = -1.0f;
            pos.z = Jitter(Z(p->pos), side);
            pos.y = Y(p->pos) - 1.0f;
        }
        fn_8009BF00(&pos, &dir, p->owner, -1, 10.0f);
    }
}
