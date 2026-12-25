#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" F32 lbl_80406F70;                    // pi / 2
extern "C" F32 lbl_80406F68;                    // pi
extern "C" char gEvents[];                 // message dispatcher
extern "C" GP(char) gGame;               // front-end state (+0x516c fader)
extern "C" GP(char) gWorld;
extern "C" GP(char) gWater;
extern "C" GP(char) gSplashes;               // water manager
struct Probe { char pad[4]; VS1(a) virtual void Get(void* out); };
struct State { char pad[4]; VS5(a) virtual void Enter(); };
struct Chan { U32 flags; char p4[0xcc]; };
struct Anims { char p0[0x1a4]; GP(Chan) chans; char p1a8[8]; S32 upper; S32 p1b4; S32 lower; };
struct Player {
    char p0[0x34]; Vec3f pos; Mtx33 rot; Vec3f vel; char p70[8]; F32 f78; char p7c[0x10]; S32 f8c, f90; char p94[0x80]; F32 f114; char p118[0x234];
    Vec3f feet; char p358[0x14]; F32 yaw; char p370[0x54];
    GP(Probe) floor; GP(Probe) ceiling; GP(Probe) inWater; GP(Probe) surface; GP(Probe) material; char p3d8[0x5820]; GP(Anims) anims;
    bool Ghost() { return f8c != 0 && f90 <= 0; }
};
struct Config { F32 f0, f4, f8, fc, f10; };
struct Swim {
    GP(Player) pl; GP(char) vt; GP(Config) cfg; char pc[0xa4]; GP(State) cur; GP(State) next; char walk[0x25c]; char ride[0x24c];
    S32 state; F32 f564; S32 f568; F32 f56c; Vec3f f570; S32 diving; char p580[0xc]; F32 pitch; char p590[0x1c]; F32 surf; S32 under; S32 f5b4; char p5b8[4]; S32 f5bc;
    F32 f5c0; S32 material; F32 f5c8;
};
extern "C" {
void fn_8011BDD8(Anims*, int);
void fn_8011BC54(Anims*, int, int, float);
void CGameMgr_ShowHint(char*, int, float, int);
float asinf(float);                       // asinf
float atan2f(float, float);                // atan2f
float fn_802DD1A8(char*, int);
int fn_801505CC(Swim*, Vec3f*);
int fn_80088880(char*, int, Vec3f*);
int Sfx_Play3DAtPos(const char*, Vec3f*, int);
int fn_802FC390(char*, int, int, Vec3f*, Vec3f*);
int fn_802FC2FC(char*, int, Vec3f*);
int ParticleEffect_Spawn(const char*, Vec3f*, int, int, int, float, float, int, float, float, int, int, int, int);
char* ParticleEmitter_Create(const char*, Vec3f*, int, int, int, int, int, int, int);
int fn_80294D88(char*, float);
void CEventDispatcher_Send(char*, int, int, Player*, char*);
}
static inline float Atan2(float x, float z)
{
    if (z == 0.0f) {
        if (x == 0.0f) return 0.0f;
        if (x > 0.0f) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return atan2f(x, z);
}
static inline float Yaw(const Vec3f& v) { return Atan2(v.x, v.z); }
static inline Vec3f Fwd(const Mtx33& M) { return Vec3f(M.m[6], M.m[7], M.m[8]); }
static inline Vec3f Up(const Mtx33& M) { return Vec3f(M.m[3], M.m[4], M.m[5]); }
static inline void Flip(Vec3f& v) { v = Vec3f(-v.x, -v.y, -v.z); }
static inline float Y(const Vec3f& v) { return v.y; }
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
// Enter the swim state: clear the transient fields, stop the two animation channels with flag 0x80, derive the facing
// from the body's forward (or up) vector and its pitch (+0x58c), query the water surface (+0x5ac) and its material
// (+0x5c4), find the entry point (fn_801505CC) and spawn the matching effect/sound, then select the active controller.
extern "C" State* fn_8014E160(Swim* s)
{
    s->diving = 1;
    s->f5b4 = 0;
    Anims* a = s->pl->anims;
    if (a->chans[a->upper].flags & 0x80) fn_8011BDD8(a, 0);
    a = s->pl->anims;
    if (a->chans[a->lower].flags & 0x80) fn_8011BC54(a, a->lower, 0, 1.0f);
    CGameMgr_ShowHint(gGame + 0x516c, 0, 0.0f, 0);
    const Mtx33& M = s->pl->rot;
    Vec3f v;
    v = Fwd(M);
    if (Y(v) > 0.9999f) {
        s->pitch = -lbl_80406F70;
        v = Up(M);
        Flip(v);
    } else if (Y(v) < -0.9999f) {
        s->pitch = lbl_80406F70;
        v = Up(M);
    } else {
        s->pitch = asinf(-Y(v));
    }
    s->pl->yaw = Yaw(v);
    s->pl->f78 = 0.0f;
    s->state = 2;
    s->pl->surface->Get(&s->surf);
    s->under = s->state == 2 || (s->state == 3 && s->surf - s->pl->feet.y < s->cfg->fc);
    s->pl->material->Get(&s->material);
    if (s->material != -1) s->f5c8 = fn_802DD1A8(gWater, s->material);
    s->f5c0 = 0.0f;
    s->f56c = s->pitch;
    s->f568 = 0;
    s->f564 = 0.0f;
    Zero(s->f570);
    s->f5bc = 0;
    PORT_TEMP0(Vec3f, hit);
    int r = fn_801505CC(s, &hit);
    if (r != -1) {
        if (s->pl->vel.y < -1.0f) {
            fn_80088880(PORT_F(GP(char), gWorld, 0x38fc), 1, &hit);
            Sfx_Play3DAtPos("g_entr_wtr", &hit, 0);
            if (r != -2) {
                fn_802FC390(gSplashes, 2, r, &hit, &s->pl->vel);
                { PORT_TEMP(Vec3f, at)(hit); fn_802FC2FC(gSplashes, r, &at); }
            } else {
                fn_802FC390(gSplashes, 2, -2, &hit, &s->pl->vel);
                { PORT_TEMP(Vec3f, at)(hit); fn_802FC2FC(gSplashes, -2, &at); }
            }
        } else {
            ParticleEffect_Spawn("Jump_out", &hit, 0, 0, 0, 0.0f, 1.0f, 0, 1.0f, 1.0f, 0, -1, 0, 0);
            Sfx_Play3DAtPos("water_enter", &hit, 0);
            if (r != -2) {
                fn_802FC390(gSplashes, 1, r, &hit, &s->pl->vel);
                { PORT_TEMP(Vec3f, at)(hit); fn_802FC2FC(gSplashes, r, &at); }
            } else {
                fn_802FC390(gSplashes, 1, -2, &hit, &s->pl->vel);
                { PORT_TEMP(Vec3f, at)(hit); fn_802FC2FC(gSplashes, -2, &at); }
            }
        }
    }
    if (s->pl->vel.y < -1.0f && !s->pl->Ghost() && s->pl->f114 == 0.0f) {
        PORT_TEMP0(F32, floor);
        s->pl->floor->Get(&floor);
        if (Y(s->pl->pos) - floor > 1.0f) {
            char* fx = ParticleEmitter_Create("swim_bubbles", &s->pl->pos, 0, 0, 0, 0, 0, 0, -1);
            if (fx) fn_80294D88(fx, 1.0f);
        }
    }
    CEventDispatcher_Send(gEvents, 0x200c3, 0, s->pl, 0);
    if (s->under) s->next = (State*)s->walk;
    else s->next = (State*)s->ride;
    s->cur = s->next;
    s->cur->Enter();
    return s->cur;
}
