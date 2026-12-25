// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=a1+0x918=0x4a000000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=0
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=5
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=3
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x918=0x3f800000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=0,0x92606364=0
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=0,a1+0x3c=0xc1200000,a1+0x38=0x40800000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=0,a1+0x3c=0xc1200000,a1+0x918=0x40200000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=1,a1+0x918=0x41200000,a1+0xa2c=0x40900000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=1,a1+0x918=0x40000000,a1+0x38=0x40600000
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=1,a1+0x918=0x3f000000,a1+0x974=0,a1+0x38=0
// ppcdiff-run: PPC_POKE=a1+0x918=0x41200000,a1+0x83c=0x40000000,a1+0x844=0x40400000,a1+0x834=0x41a00000,a1+0x908=0x92600000,a1+0x34=0,a1+0x38=0x40000000,a1+0x3c=0x41200000,a1+0x90c=0,a1+0x910=0,a1+0x914=0,0x9260036c=0,a1+0x974=4,a1+0xa2c=0x40000000,0x803D5278=0x3d4ccccd,a1+0x91c=0x3f800000,a1+0x934=1,a1+0x210=1,0x92606364=1,a1+0x918=0x40e00000,a1+0xa2c=0x40a00000
#include "math/vec.h"
struct Npc {
    char p0[0x34 - 0x0];
    Vec3f pos;
    Mtx33 rot;
    Vec3f vel;
    char p70[0x210 - 0x70];
    S32 f210;
    char p214[0x36c - 0x214];
    F32 yaw;
    char p370[0x834 - 0x370];
    F32 f834;
    char p838[0x83c - 0x838];
    F32 f83c;
    char p840[0x844 - 0x840];
    F32 f844;
    char p848[0x908 - 0x848];
    GP(Npc) target;
    Vec3f targetPos;
    F32 dist;
    F32 targetYaw;
    char p920[0x934 - 0x920];
    S32 phase;
    char p938[0x974 - 0x938];
    S32 f974;
    char p978[0xa20 - 0x978];
    S32 fa20;
    char pa24[0xa2c - 0xa24];
    F32 fa2c;
    char pa30[0x6364 - 0xa30];
    S32 f6364;
};
static inline Vec3f& Pos(Npc* s) { return s->pos; }
static inline Mtx33& Rot(Npc* s) { return s->rot; }
static inline Vec3f& Vel(Npc* s) { return s->vel; }
extern "C" {
extern F32 lbl_80406F68;   // pi
extern F32 lbl_80406F6C;   // 2 pi
extern F32 lbl_80406F88;   // degrees -> radians
extern F32 lbl_803D5278[]; // frame time
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
void fn_801E8AE8(Npc*, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
void fn_80205B5C(Npc*, float, float, float);
float fn_8018C24C(float, float);
}
static inline float WrapPi(float a)
{
    if (a > 1000.0f || !(a >= -1000.0f)) a = 0.0f;
    while (a < -lbl_80406F68) a += lbl_80406F6C;
    while (a > lbl_80406F68) a -= lbl_80406F6C;
    return a;
}
static inline float Atan2(float y, float x)
{
    float r;
    if (x == 0.0f) {
        if (y == 0.0f) r = 0.0f;
        else if (!(y <= 0.0f)) r = lbl_80406F68 * 0.5f;
        else r = -lbl_80406F68 * 0.5f;
    } else r = fn_8018C24C(y, x);
    return r;
}
static inline float Y(const Vec3f& v) { return v.y; }
static inline void SetX(Vec3f& v, float a) { v.x = a; }
static inline void SetY(Vec3f& v, float a) { v.y = a; }
static inline void SetZ(Vec3f& v, float a) { v.z = a; }
// Follower state machine (+0x934: 0 start, 1 chase, 5 done): steers toward the target at +0x90c.
extern "C" void fn_800BC508(Npc* s)
{
    if (!(s->dist <= 1000000.0f)) {
        fn_800B65C8(s, 1);
        return;
    }
    Vec3f v(0.0f, 0.0f, 0.0f);
    s->vel = v;
    s->fa20 = 0;
    fn_801E8AE8(s, 0.0f);
    switch (s->phase) {
    case 0:
        fn_8023B8C8(s, 0x100, 0, 0, 0);
        s->f974 = 4;
        fn_80205B5C(s, s->targetYaw, 0.5f, 0.0f);
        fn_800B6808(s, 1);
        break;
    case 1:
        if (s->dist < s->f83c) {
            fn_800B6808(s, 5);
            return;
        }
        if (s->f210 == 0) fn_80205B5C(s, s->targetYaw, 0.0f, 0.0f);
        if (s->target->f6364 == 0) {
            Vec3f d = Pos(s) - s->targetPos;
            float a = Atan2(d.x, d.z);
            a = WrapPi(a - s->target->yaw);
            if (!(__builtin_fabsf(a) <= lbl_80406F88 * 90.0f)) {
                if (!(s->dist >= s->f844)) {
                    fn_800B6808(s, 5);
                    return;
                }
                s->fa20 = 1;
                fn_801E8AE8(s, 3.0f);
                v = s->vel;
            } else {
                s->fa20 = 0;
            }
        } else {
            SetX(v, 1.0f);
            float lim = s->f834 * 0.5f;
            if (!(s->dist <= lim)) SetZ(v, 1.0f);
            else if (!(s->dist >= lim - 3.0f)) SetZ(v, -1.0f);
            if (!(s->dist >= 1.0f)) SetZ(v, -5.0f);
            if (!(s->fa2c >= 4.5f)) s->fa2c += lbl_803D5278[0] * 1.5f;
            if (!(s->fa2c <= 4.5f)) s->fa2c = 4.5f;
            v = v * s->fa2c;
            v = v * Rot(s);
            s->vel = v;
        }
        if (!(Pos(s).y >= Y(s->targetPos) + 1.5f)) s->f974 |= 4;
        else if (!(Pos(s).y <= Y(s->targetPos) + 2.5f)) s->f974 &= ~4;
        if (s->f974 == 4) SetY(v, 0.5f);
        else SetY(v, -0.5f);
        s->vel = v;
        break;
    case 5:
        fn_800B65C8(s, 7);
        break;
    }
}
