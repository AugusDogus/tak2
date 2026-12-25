#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern F32 lbl_803D5278[4];              // frame time (.bss, member of a larger struct)
void AvatarSetScriptVarFloat(void*, const char*, float, int);
void fn_80287EC4(Vec3f*, Vec3f*, int);
int WindMgr__CollectActive(int, int);
void fn_80289F10(int, int);
}
static inline Vec3f MulCol(const Mtx33& M, const Vec3f& v)
{
    return Vec3f(v.x * M.m[0] + v.y * M.m[1] + v.z * M.m[2],
                 v.x * M.m[3] + v.y * M.m[4] + v.z * M.m[5],
                 v.x * M.m[6] + v.y * M.m[7] + v.z * M.m[8]);
}
struct Mat3 : Mtx33 {
    // Diagonal scale matrix.
    Mat3(const Vec3f& s)
    {
        m[0] = s.x; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = s.y; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = s.z;
    }
};
static inline float Y(const Vec3f& v) { return v.y; }
static inline float Z(const Vec3f& v) { return v.z; }
static inline void AddY(Vec3f& v, float k) { v.y += k; }
struct Player {
    char p0[0x2d4];
    F32 gravity;                         // +0x2d4
    char p2d8[0x74];
    Vec3f feet;                          // +0x34c
    char p358[0x28];
    Mtx33 frame;                         // +0x380
    Vec3f want;                          // +0x3a4
};
struct Config { F32 f0, f4, f8, fc, f10; };
struct Swim {
    GP(Player) pl;
    GP(char) vt;
    GP(Config) cfg;
    char pc[0xa0];
    F32 forwardDrag;                     // +0xac
    char pb0[0x4b0];
    U32 state;                           // +0x560
    char p564[0xc];
    Vec3f vel;                           // +0x570
    char p57c[4];
    Vec3f acc;                           // +0x580
    F32 pitch, lastPitch;                // +0x58c
    Vec3f lastFeet;                      // +0x594
    char p5a0[0xc];
    F32 surf;                            // +0x5ac
    S32 under;
    S32 f5b4, f5b8;
    char p5bc[0x10];
    F32 spring, rise, drag;              // +0x5cc
};
// Player state (swimming / floating) velocity step. Remembers last frame's values, takes the player's wanted velocity
// (pl+0x3a4) into body space (matrix pl+0x380), scales it by the state's drag factors (s+0x5d4 sideways and up, s+0xac
// forward), subtracts it from s+0x570 and turns the result back to the world as the correction s+0x580. The vertical
// part gets a buoyancy term from the depth s+0x5ac - s+0x598 against the limits in s+8 (never below -gravity). The
// forward speed goes to the animation.
extern "C" void fn_8014E9A8(Swim* s)
{
    float dt = lbl_803D5278[0];
    s->lastPitch = s->pitch;
    s->lastFeet = s->pl->feet;
    s->f5b8 = s->f5b4;
    Vec3f v = s->pl->want;
    if (WindMgr__CollectActive(0, 1) && !IsZero(dt, 1.0f)) {
        PORT_TEMP(Vec3f, zero)(0.0f, 0.0f, 0.0f);
        fn_80289F10(0, 0);
        fn_80287EC4(&s->lastFeet, &zero, 1);
    }
    v = MulCol(s->pl->frame, v);
    Vec3f d = v * Mat3(Vec3f(s->drag, s->drag, s->forwardDrag));
    s->acc = s->vel - d;
    s->acc = s->acc * s->pl->frame;
    float depth = s->surf - Y(s->lastFeet);
    float lift = 0.0f;
    if (s->state & 2) {
        if (depth < s->cfg->fc) lift = s->spring * (depth - s->cfg->f8);
        else if (s->state == 2) lift = s->spring * (s->cfg->fc - s->cfg->f8);
        else if (depth < s->cfg->f10) lift = s->rise * (s->cfg->f10 - depth);
    } else {
        if (depth < s->cfg->f8) lift = s->spring * (depth - s->cfg->f8);
    }
    if (lift < -s->pl->gravity) lift = -s->pl->gravity;
    AddY(s->acc, lift);
    AvatarSetScriptVarFloat(s->pl, "longitudinalSpeed", Z(v), 0);
}
