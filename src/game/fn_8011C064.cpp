// ppcdiff-run: PPC_ARGS=a2=5,a4=0
// ppcdiff-run: PPC_ARGS=a2=6
// ppcdiff-run: PPC_ARGS=a2=0x1c
// ppcdiff-run: PPC_ARGS=a2=4,a4=1
// ppcdiff-run: PPC_ARGS=a2=0x15
// ppcdiff-run: PPC_ARGS=a2=0xd
// ppcdiff-run: PPC_ARGS=a2=8
// ppcdiff-run: PPC_ARGS=a2=7
// ppcdiff-run: PPC_ARGS=a2=0x16
// ppcdiff-run: PPC_ARGS=a2=9
// ppcdiff-run: PPC_ARGS=a2=0x1d
// ppcdiff-run: PPC_ARGS=a2=3
#include "port/types.h"
struct Weapon { char pad[0x50]; char m50[0x354]; S32 mode; };
struct Held;
extern "C" {
int fn_800862D4(char*, int);
int fn_80086358(char*, int);
struct Player;
void fn_80115440(Player*, int, int);
void fn_80117BD8(Player*, int, int);
void fn_8011E288(Weapon*, int);
void fn_8020B34C(Held*);
int fn_802B01D4(char* p, float t);
}
struct Held { char pad[0x5e0]; S32 m5e0; void Release() { m5e0 = 1; fn_8020B34C(this); } };
struct Actor { char pad[0x11c]; char m11c[4]; };
struct Player { char pad[0x80]; GP(Actor) actor; char pad84[0x5b78]; Weapon weapon; char pad5fa4[0x534]; GP(Held) held; };
struct Inv;
extern "C" void fn_8011B954(Inv*);
struct Inv { char pad0[4]; S32 m4; char pad8[0x1a8]; S32 m1b0, m1b4, m1b8, m1bc, m1c0, m1c4; char pad1c8[0x54]; GP(Player) o; };
static inline void SetMode(Weapon* w, int anim, int m) { fn_80086358(w->m50, anim); w->mode = m; }
static inline void Play(Inv* s, int anim, int m)
{
    fn_800862D4(s->o->weapon.m50, anim);
    SetMode(&s->o->weapon, anim, m);
    fn_8011E288(&s->o->weapon, 1);
}
// Start a reaction of the given kind on the player's reaction component (s; player at +0x21c): unless `keep`, the
// current one is ended first. Kinds 5, 6 and 0x1c play their animation with their own blend weight; kinds 4, 0x15,
// 0xd and 8 are hits (animation, move flags 0x3e8001a for 0.2 s, and the carried object at +0x64d8 is dropped).
extern "C" int fn_8011C064(Inv* s, U32 kind, int arg, int keep)
{
    if (!keep) fn_8011B954(s);
    s->m1b0 = kind;
    s->m1b4 = arg;
    int anim = -1;
    int hit = 0;
    int flags = 0;
    float t = 0.0f;
    switch (kind) {
    case 0: break;
    case 5:
        anim = 3;
        Play(s, 3, 0xf);
        fn_80115440(s->o, 3, 1);
        s->m1c4 = 5;
        break;
    case 6:
        anim = 0x24;
        Play(s, 0x24, 0x10);
        s->m1c4 = 6;
        break;
    case 0x1c:
        anim = 0x54;
        Play(s, 0x54, 0x18);
        s->m1c4 = 0x1c;
        break;
    case 4: anim = 4; t = 0.2f; hit = 1; flags = 0x3e8001a; break;
    case 0x15: anim = 5; t = 0.2f; hit = 1; flags = 0x3e8001a; break;
    case 0xd: anim = 0x35; t = 0.2f; hit = 1; flags = 0x3e8001a; break;
    case 8: anim = 0x23; t = 0.2f; hit = 1; flags = 0x3e8001a; break;
    default: break;
    }
    if (anim != -1) Play(s, anim, 1);
    if (hit) {
        if (s->o->held) s->o->held->Release();
    }
    if (t > 0.0f) {
        fn_80117BD8(s->o, flags, 0x1000);
        fn_802B01D4(s->o->actor->m11c, t);
    }
    s->m4 = s->m1b0;
}
