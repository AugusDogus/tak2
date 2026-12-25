// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=4,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=2,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=11,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=0,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=0,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=11,a2+0x78=0,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=4,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=0,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=10,a2+0x78=0,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=11,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=10,a2+0x78=4,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=4,a2+0x78=2,a2+0xe8=5
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=1,fn_800D43A8=3 PPC_POKE=a2+4=1,a2+0x78=4,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=0,a2+0x78=0,a2+0xe8=16
// ppcdiff-run: PPC_ARGS=a3=0 PPC_RET=fn_8025265C=0,fn_800D43A8=12 PPC_POKE=a2+4=1,a2+0x78=2,a2+0xe8=17
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x824=0xb
// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x824=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Model;
struct Ai {              // 0xe4 bytes, +0x824
    S32 kind;                   // +0x824
    char p4[8];
    F32 health;                 // +0x830
    char p10[0x70 - 0x10];
    S32 helperCount;            // +0x894
    S32 mode;                   // +0x898
    S32 helpers[3];             // +0x89c
    char p84[0xb8 - 0x84];
    S32 fb8, fbc, fc0, fc4, fc8, fcc;
    char pd0[0xe0 - 0xd0];
    S32 fe0;                    // +0x904
};
struct Act { S32 state; S32 w[19]; };       // 0x50 bytes, +0x928
struct Look { S32 w[6]; };                  // 0x18 bytes, +0x978
struct Move { S32 w[6]; };                  // 0x18 bytes, +0xa20
struct Hits { S32 w[16]; };                 // 0x40 bytes, +0xa38
struct Snapshot {        // 0x210 bytes, then the base class's part
    F32 speed;
    Ai ai;
    Act act;                    // +0xe8
    Look look;                  // +0x138
    Move move;                  // +0x150
    Hits hits;                  // +0x168
    Vec3f home, goal;           // +0x1a8
    F32 height;                 // +0x1c0
    Vec3f half;                 // +0x1c4
    S32 f1d0, f1d4;
    char name[0x38];            // +0x1d8
};
struct Entity {
    char p0[0x30];
    virtual void v0(); VS8(a) VS8(b) VS8(c) VS8(d) VS4(e)
    virtual void SetMode(int);           // slot 37
};
struct Creature : Entity {
    Vec3f pos;                  // +0x34
    char p40[0x80 - 0x40];
    GP(Model) model;            // +0x80
    char p84[0x534 - 0x84];
    F32 gravity;                // +0x534
    char p538[0x7e8 - 0x538];
    F32 speed;                  // +0x7e8
    char name[0x38];            // +0x7ec
    Ai ai;                      // +0x824
    char p908[0x928 - 0x908];
    Act act;                    // +0x928
    Look look;                  // +0x978
    char p990[0xa20 - 0x990];
    Move move;                  // +0xa20
    Hits hits;                  // +0xa38
    char pa78[0xa84 - 0xa78];
    Vec3f home, goal;           // +0xa84
    Vec3f half;                 // +0xa9c
    F32 height;                 // +0xaa8
    char paac[0xac0 - 0xaac];
    S32 fac0, fac4;
    int State() { return act.state; }
};
extern "C" {
char* fn_80190DEC(char* dst, const char* src);
int fn_800D7278(Creature*);
int fn_80093B94(Creature*, char* p, int save);
int fn_800D7280(Creature*);
void fn_800D7C30(Creature*, Vec3f* v, float f);       // in a2=3
void fn_8025145C(Creature*, int);
int fn_80251500(Creature*, const char*);
void fn_80251C28(Creature*);
int fn_80251C44(Creature*, const char*, Vec3f* v);    // in a3=3
void fn_80206BCC(Creature*, float);
int fn_8025265C(Creature*);
void fn_80252418(Creature*);
int fn_800D43A8(Creature*, float);
int fn_800D34A0(Creature*);
void fn_8027734C(Model*, int);
void fn_802523D0(Creature*);
int fn_800D7AF4(Creature*, float, float, float, float);
void fn_800B65C8(Creature*, int);
}

// Character state snapshot: save (flag != 0) copies the animation/physics block of the character o (+0x824.., +0x928, +0x978,
// +0xa20..) into the buffer s; restore (flag == 0) copies it back, re-registers the bone sets for the club state (o[0x824] == 1) and
// resumes the per-state behaviour (o[0x898] == 4 / 2), then lets fn_800D7AF4 re-apply the landing state.
extern "C" void fn_800D72BC(Creature* o, Snapshot* s, int flag)
{
    if (flag) {
        s->speed = o->speed;
        s->ai = o->ai;
        s->ai.fe0 = 0;
        s->ai.fb8 = 0;
        s->ai.fbc = 0;
        s->ai.fc4 = 0;
        s->ai.fc8 = 0;
        s->ai.fc0 = 0;
        s->ai.fcc = 0;
        if (o->ai.kind == 0xb) s->ai.helperCount = o->ai.helperCount;
        else s->ai.helperCount = 0;
        for (int i = 0; i < 3; i++) s->ai.helpers[i] = 0;
        s->hits = o->hits;
        s->move = o->move;
        s->act = o->act;
        s->look = o->look;
        s->home = o->home;
        s->goal = o->goal;
        s->f1d0 = o->fac0;
        s->f1d4 = o->fac4;
        s->height = o->height;
        s->half = o->half;
        fn_80190DEC(s->name, o->name);
    } else {
        o->speed = s->speed;
        o->ai = s->ai;
        o->hits = s->hits;
        o->move = s->move;
        o->act = s->act;
        o->look = s->look;
        o->home = s->home;
        o->goal = s->goal;
        o->fac0 = s->f1d0;
        o->fac4 = s->f1d4;
        o->height = s->height;
        fn_800D7C30(o, &s->half, o->height);
        fn_80190DEC(o->name, s->name);
        if (o->ai.kind == 1) {
            fn_8025145C(o, 9);
            fn_80251500(o, "thighright");
            fn_80251500(o, "thighleft");
            fn_80251500(o, "bicepright");
            fn_80251500(o, "handright");
            fn_80251500(o, "bicepleft");
            fn_80251500(o, "handleft");
            fn_80251500(o, "head");
            fn_80251500(o, "spine1");
            fn_80251500(o, "club3");
            fn_80251C28(o);
            PORT_TEMP0(Vec3f, v);
            v.Set(0.5f, 0.5f, 0.5f);
            fn_80251C44(o, "head", &v);
            v.Set(0.25f, 0.25f, 0.25f);
            fn_80251C44(o, "club3", &v);
            o->SetMode(1);
        }
        if (o->ai.mode == 4) {
            fn_80206BCC(o, 0.0f);
            if (fn_8025265C(o)) fn_80252418(o);
            if (o->ai.kind == 4 && fn_800D43A8(o, 6.0f) <= 9) fn_800D34A0(o);
            if (o->ai.kind == 0xa && fn_800D43A8(o, 6.0f) <= 4) fn_800D34A0(o);
        } else if (o->ai.mode == 2) {
            fn_80206BCC(o, 0.35f);
            fn_8027734C(o->model, 1);
            if (!fn_8025265C(o)) fn_802523D0(o);
        }
    }
    fn_80093B94(o, (char*)s + fn_800D7278(o), flag);
    if (!flag) {
        if (o->ai.kind == 0 && (o->State() == 0x10 || o->State() == 0x11)) {
            fn_800D7AF4(o, 0.5f, 0.8f, 0.5f, -100.0f);
            o->gravity = -9.81f;
            o->ai.health = 1.2f;
            o->pos = o->home;
            fn_800B65C8(o, 1);
        } else if (o->ai.kind == 1 && o->act.state == 0x10) {
            fn_800B65C8(o, 1);
        }
    }
    fn_800D7280(o);
}
