// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x85c=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x85c=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=1,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=1,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=0,a1+0x908=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x85c=0,a1+0x908=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0x10,0x80404F64=0x92200000,0x92200000=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0x10,0x80404F64=0x92200000,0x92200000=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92210004=7,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=1,a1+0x908=0x92100000,0x80405708=0,0x80404F64=0x92200000,0x922003a0=0x92210000,0x92210004=7,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x4000000
// ppcdiff-sweep: prange=0x92000824:0:11 PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x864=0,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x9000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0x824=0xffffffff
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=6,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x09000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=6,a1+0x80=0x92300000,0x923000f0=0x92310000,0x9231000a=0x00000000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=5,a1+0x824=7
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=0,a1+0x934=3
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x960=1
#include "port/types.h"
#include "math/vec.h"
struct AnimState { char p0[0xa]; S16 id; };
struct AnimCtl { char p0[0x8c]; F32 f8c; char p90[0x60]; GP(AnimState) st; };
struct Flags {
    U32 v;
    Flags() {}
    Flags(const Flags& o) : v(o.v) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; }
};
extern "C" S32 lbl_80405708;
struct Body { char p0[0x10c]; S32 f10c; };
struct Actor { virtual Body* A0(); virtual Body* A1(); virtual Body* A2(); virtual Body* A3(); virtual Body* A4(); virtual Body* Obj(); };
struct Npc;
static inline Actor* AsActor(Npc* n) { Actor* a = 0; if (n) a = (Actor*)((char*)n + 0x190); return a; }
struct Npc {
    char p0[0x14]; Flags f14; char p18[0x10]; GP(Body) f28;
    char p2c[8]; Vec3f pos;
    char p40[0x24]; Vec3f vel;
    char p70[0x10]; GP(AnimCtl) model;
    char p84[0x128 - 0x84]; Flags f128; char p12c[0x24c - 0x12c]; S32 f24c; S32 f250; char p254[0x2a4 - 0x254]; F32 yaw;
    char p2a8[0x374 - 0x2a8]; GP(Actor) f374; GP(Body) f378;
    char p37c[0x534 - 0x37c]; F32 f534;
    char p538[0x77c - 0x538]; S32 damage; char p780[0x7e4 - 0x780]; S32 f7e4;
    char p7e8[0x824 - 0x7e8]; S32 stance; char p828[0xc]; F32 rangeLen; F32 range;
    char p83c[4]; F32 nearRange;
    char p844[8]; F32 reachLen; F32 reach;
    char p854[8]; S32 f85c; S32 f860; S32 f864; S32 f868; S32 f86c; S32 f870;
    S32 f874; S32 f878; S32 f87c; S32 armed;
    char p884[4]; F32 stopDist;
    char p88c[8]; S32 helpers; S32 carry; GP(Npc) helper[5];
    char p8b0[0x8dc - 0x8b0]; GP(void) effect;
    char p8e0[8]; S32 sound; S32 sound2;
    char p8f0[0x904 - 0x8f0]; S32 f904; GP(Npc) target; Vec3f targetPos; F32 dist;
    char p91c[0xc]; S32 state;
    char p92c[8]; S32 phase;
    char p938[0xc]; S32 drop; F32 volume; GP(Npc) recruit;
    char p950[0x10]; S32 busy; F32 busyStart;
    F32 timeout; char p96c[0xc]; Vec3f aim; F32 aimYaw; F32 turn; F32 aimDistSq;
    char p990[0xa20 - 0x990]; S32 fa20;
    S32 fa24; S32 fa28; F32 fa2c; F32 fa30; F32 fa34;
    char pa38[0xa7c - 0xa38]; GP(void) group;
    char pa80[4]; Vec3f home; Vec3f startPos;
    char pa9c[0x10]; GP(Vec3f) way[5]; S32 wayIndex;
    const Vec3f& Pos() const { return pos; }
    const Vec3f& Aim() const { return aim; }
    Vec3f& PosW() { return pos; }
    void SetTarget(Actor* a)
    {
        f374 = a;
        if (f374 != 0) {
            f28 = f374->Obj();
            f378 = f374->Obj();
            if (lbl_80405708 != 0) f378->f10c |= lbl_80405708;
        } else {
            f28 = 0;
            f378 = 0;
        }
    }
    void SetRange(float r) { rangeLen = r; range = r * r; }
    void SetReach(float r) { reachLen = r; reach = r * r; }
    int Anim() { return model->st->id; }
};
#include "game/vtab.h"
// Character body (vptr at +0x30): slot 37 = SetMode(int).
struct Ch {
    char pad[0x30];
    virtual void v0(); VS8(a) VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void SetMode(int);
};
// Follower sub-object at +0x40c (vptr at +0xa0): slot 11 = SetTarget(obj).
struct Fol {
    char pad[0xa0];
    virtual void f0(); VS8(a) VS2(b)
    virtual void SetTarget(int);
};
struct Level { S32 f0; S32 id; };
struct World { char p0[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(World) lbl_80404F64;
extern Flags lbl_80407070, lbl_80405C20, lbl_80405BCC;
extern S32 lbl_80405708;
extern S32 lbl_80405F88;               // RNG
extern F32 lbl_80406F6C;               // 2 pi
extern F32 lbl_803D527C[];             // game time
void fn_800B5820(Npc*, Vec3f*);
void fn_800B65C8(Npc*, int);            // set state
void fn_800B6808(Npc*, int);           // set action
int fn_800D0D74(Npc*, int);
float fn_800D4478(Npc*);
int fn_800D7AF4(Npc*, float, float, float, float);
float fn_8018D25C(float);              // cosf
float fn_8018D424(float);              // sinf
float fn_801CDFCC(S32* seed, float lo, float hi);
void fn_801E8AE8(Npc*, float);
int fn_80206B40(Npc*, Vec3f*, float, float, int);
void fn_8020B34C(Npc*);
void fn_8020B538(Npc*, float, float);
int fn_8023B8C8(Npc*, int, int, int, int);   // play animation
void fn_8025145C(Npc*, int);
int fn_80251500(Npc*, const char*);
void fn_80251C28(Npc*);
int fn_80251C44(Npc*, const char*, Vec3f*);
void fn_80252418(Npc*);
void* fn_8026C034();
int fn_8026C3A4(void*, const char*, int);
}
static inline void SetY(Vec3f& v, float y) { v.y = y; }
static inline void SetZ(Vec3f& v, float z) { v.z = z; }
extern "C" void fn_800B8D04(Npc* s)
{
    if (s->busy != 0) return;
    switch (s->phase) {
    case 0:
        s->home = s->pos;
        s->startPos = s->home;
        s->SetTarget(0);
        switch (s->stance) {
        case -1:
            return;
        case 5:
            fn_8020B538(s, 0.5f, 0.8f);
            break;
        case 0:
            fn_800D0D74(s, 0);
            fn_800D7AF4(s, 0.5f, 0.8f, 0.5f, 0.7f);
            fn_8020B538(s, 0.5f, 0.8f);
            if (s->f864 != 0) {
                fn_801E8AE8(s, 2.5f);
                fn_8023B8C8(s, 0x1600, 0, 0, 0);
                fn_800B65C8(s, 1);
                s->busy = 1;
                s->busyStart = lbl_803D527C[0];
                return;
            }
            break;
        case 2: {
            s->f250 = 1;
            s->f24c = 1;
            fn_8020B34C(s);
            s->f860 = 1;
            fn_800B65C8(s, 1);
            Vec3f v(0.0f, 0.0f, 0.0f);
            fn_800D7AF4(s, 0.65f, 1.0f, 0.65f, 0.7f);
            if (s->f85c != 0) return;
            fn_800D0D74(s, 0);
            fn_8020B538(s, 0.5f, 0.8f);
            return;
        }
        case 1:
            if (lbl_80404F64->level->id == 7) s->f128 = lbl_80407070;
            fn_8025145C(s, 9);
            fn_80251500(s, "thighright");
            fn_80251500(s, "thighleft");
            fn_80251500(s, "bicepright");
            fn_80251500(s, "handright");
            fn_80251500(s, "bicepleft");
            fn_80251500(s, "handleft");
            fn_80251500(s, "head");
            fn_80251500(s, "spine1");
            fn_80251500(s, "club3");
            fn_80251C28(s);
            {
                PORT_TEMP(Vec3f, v)(0.5f, 0.5f, 0.5f);
                fn_80251C44(s, "head", &v);
            }
            {
                PORT_TEMP(Vec3f, v)(0.25f, 0.25f, 0.25f);
                fn_80251C44(s, "club3", &v);
            }
            ((Ch*)s)->SetMode(1);
            fn_8020B538(s, 1.5f, 1.5f);
            s->SetRange(15.0f);
            s->SetReach(7.0f);
            if (s->f864 != 0) {
                int r = fn_8026C3A4(fn_8026C034(), "GM_WarriorSpawnPath", -1);
                if (r != 0) {
                    ((Fol*)((char*)s + 0x40c))->SetTarget(r);
                    fn_800B65C8(s, 0x15);
                    return;
                }
            }
            break;
        case 7:
            fn_800D7AF4(s, 0.9f, 1.0f, 0.9f, 0.7f);
            fn_8020B538(s, 1.0f, 1.0f);
            fn_800B65C8(s, 1);
            return;
        case 6: {
            Vec3f v;
            Vec3f unused;
            s->SetTarget(AsActor(s->target));
            s->f14 = lbl_80405C20 | lbl_80405BCC;
            int zero = 0;
            float a = fn_801CDFCC(&lbl_80405F88, 0.0f, lbl_80406F6C);
            s->aimYaw = a;
            float sn = fn_8018D424(a);
            float cs = fn_8018D25C(a);
            v.x = sn;
            SetZ(v, cs);
            v = s->pos + v * 4.0f;
            SetY(v, 0.0f);
            {
                PORT_TEMP(Vec3f, p)(v);
                fn_800B5820(s, &p);
            }
            fn_800B6808(s, 5);
            s->fa2c = 0.0f;
            fn_800D7AF4(s, 1.0f, 0.25f, 1.0f, -100.0f);
            s->f904 = zero;
            if (s->Anim() == 0x400) {
                s->busy = 1;
                s->busyStart = lbl_803D527C[0];
            } else if (s->Anim() == 0x900) {
                s->PosW().y = fn_800D4478(s) - 0.2f;
            }
            return;
        }
        case 4:
            fn_80252418(s);
            s->f878 = 1;
            s->carry = 4;
            s->model->f8c = 0.0f;
            fn_800D7AF4(s, 1.0f, 1.0f, 1.0f, 0.7f);
            fn_800B65C8(s, 1);
            fn_8020B538(s, 0.5f, 0.8f);
            return;
        case 8: {
            fn_800D7AF4(s, 0.9f, 0.5f, 0.9f, 0.84999996f);
            fn_800B65C8(s, 1);
            fn_8020B538(s, 0.5f, 0.5f);
            PORT_TEMP(Vec3f, v)(0.0f, 0.0f, 0.0f);
            v.Set(0.5f, 0.5f, 0.5f);
            fn_80206B40(s, &v, 0.01f, 0.0f, 0);
            return;
        }
        case 3:
            s->f878 = 1;
            fn_800D7AF4(s, 1.0f, 1.0f, 1.0f, -100.0f);
            fn_800B65C8(s, 1);
            return;
        case 9:
            s->f878 = 1;
            s->carry = 0;
            fn_8020B538(s, 0.5f, 0.8f);
            break;
        case 10:
            fn_80252418(s);
            s->f878 = 1;
            s->carry = 4;
            s->model->f8c = 0.0f;
            fn_800B65C8(s, 1);
            fn_800D7AF4(s, 1.0f, 1.0f, 1.0f, 0.7f);
            fn_800B65C8(s, 1);
            return;
        case 11:
            s->f860 = 1;
            s->f534 = 0.0f;
            fn_800B65C8(s, 1);
            return;
        }
        fn_800B65C8(s, 1);
        break;
    case 5:
        if (s->stance != 6) return;
        s->f534 = 0.0f;
        if (s->Anim() != 0x900) {
            s->PosW().y += 2.0f;
            fn_8023B8C8(s, 0x100, 0, 0, 0);
            fn_8020B538(s, 0.7f, 0.7f);
        }
        fn_800B65C8(s, 1);
        break;
    default:
        fn_800B6808(s, 0);
        break;
    }
}
