// ppcdiff: vfill=1 vstk=0
// ppcdiff-run: PPC_ARGS=f1=0.016
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0x3f800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0xbf800000
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0,0x9210006c=0,0x92100068=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0x40a00000,0x9210006c=0x3f800000,0x92100068=0xc0000000,a1+0x184=0xc2c80000,a1+0x14c=0
// ppcdiff-run: PPC_ARGS=f1=0.016 PPC_POKE=a1+0=0x92100000,0x92100064=0x40a00000,0x9210006c=0x3f800000,0x92100068=0x40000000,a1+0x184=0x42c80000,a1+0x14c=0x42c80000
// ppcdiff-run: PPC_FEWVALS=3
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { F32 dt; F32 pad[3]; };
struct Updraft { S32 id; F32 bottom, top; Vec3f pos; };
struct Slot { char pad[4]; virtual void Set(void* v); virtual void Get(Updraft* v); };   // +0x8, +0x10
struct Player {
    char p0[0x64];
    Vec3f vel;
    char p70[0x37c];
    GP(Slot) slot;
};
struct Glider {
    char p0[0x688];
    F32 pitch;
    char p68c[0x38];
    F32 speed, speedRate;
    F32 climb, climbRate;
    void SetSpeed(float v, float rate) { speed = v; speedRate = rate; }
    void SetClimb(float v, float rate) { climb = v; climbRate = rate; }
};
struct State {
    GP(Player) pl;
    char p4[0xec];
    GP(Glider) glider;
    char pf4[0x50];
    F32 climbRate;                       // +0x144
    F32 f148;
    F32 minSpeed, speedRate;             // +0x14c
    F32 f154;
    F32 dragBase, dragInduced;           // +0x158
    F32 f160, f164;
    F32 invMass;                         // +0x168
    F32 f16c, f170;
    F32 rho;                             // +0x174
    F32 gravity;                         // +0x178
    F32 f17c;
    F32 overScale;                       // +0x180
    F32 minClimb;                        // +0x184
    F32 riseScale;                       // +0x188
    F32 f18c;
    F32 over;                            // +0x190
    float Gravity(float vy)
    {
        float g = gravity;
        float k = 1.0f;
        if (!(vy <= 0.0f)) k = riseScale;
        return g * k;
    }
};
extern "C" {
extern F32 lbl_80406F68, lbl_80406F88, lbl_80406F8C;   // pi, pi / 180, 180 / pi
extern Clock lbl_803D5278;               // frame time
extern F32 lbl_80405C54;                 // forward acceleration of the last glide step
void fn_80152DE0(State* p, float dt);
float fn_80157604(State*, F32* over, float);  // lift coefficient for an angle of attack
float fn_8018C24C(float, float);         // atan2
float fn_8018D25C(float);                // cos
float fn_8018D424(float);                // sin
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (!(x <= 0.0f)) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(x, z);
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float LenXZ(const Vec3f& v) { return fn_8018CF54(v.x * v.x + v.z * v.z); }
static inline float Pitch(const Vec3f& v) { float y = v.y; return Atan2(y, LenXZ(v)); }
// Glide flight step of a player component (s; *s = player, glider state s+0xf0): from the flight path angle and the
// glider's pitch (state+0x688) the lift coefficient (fn_80157604) and the induced drag (s+0x158 + lift^2 / s+0x15c)
// give forces proportional to speed^2; the vertical speed target (state+0x6cc, floor s+0x184; gravity s+0x178,
// scaled by s+0x188 while rising) and the horizontal speed target (state+0x6c4, floor s+0x14c) are stored with their
// response rates, then the common move step runs.
extern "C" void fn_801576EC(State* s, float dt)
{
    float pitch = s->glider->pitch;
    float ps = fn_8018D424(pitch);
    float pc = fn_8018D25C(pitch);
    PORT_TEMP0(Updraft, up);
    s->pl->slot->Get(&up);
    float sq = LenSq(s->pl->vel);
    float hs = LenXZ(s->pl->vel);
    float a = -(Pitch(s->pl->vel) * lbl_80406F8C);
    float sn = fn_8018D424(a * lbl_80406F88);
    float cs = fn_8018D25C(a * lbl_80406F88);
    float cl = fn_80157604(s, &s->over, a - pitch * lbl_80406F8C);
    float rho = s->rho;
    float cd = s->dragBase + cl * cl / s->dragInduced;
    float lift = cl * rho * sq;
    float drag = cd * sq;
    float step = lbl_803D5278.dt;
    float vy = s->pl->vel.y;
    float climb = (s->invMass * (lift * cs + drag * sn) - s->Gravity(vy)) * step + vy;
    if (!(climb >= s->minClimb)) climb = s->minClimb;
    float fwd = lift * sn - drag * cs;
    s->glider->SetClimb(climb, s->climbRate);
    lbl_80405C54 = s->invMass * fwd;
    float speed = lbl_80405C54 * step + LenXZ(s->pl->vel);
    speed += s->over * step * s->overScale;
    if (!(speed >= s->minSpeed)) speed = s->minSpeed;
    s->glider->SetSpeed(speed, s->speedRate);
    fn_80152DE0(s, dt);
}
