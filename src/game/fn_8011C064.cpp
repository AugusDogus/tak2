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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/fcmp.h"
extern "C" {
void fn_800862D4(char*, int);
void* fn_80086358(void*, int);
void fn_80115440(char*, int, int);
void fn_80117BD8(char*, int, int);
void fn_8011B954(char*);
void fn_8011E288(void*, int);
void fn_8020B34C(char*);
void fn_802B01D4(char* p, float t);
}
static inline void Play(char* s, int anim, int w)
{
    fn_800862D4(F(GP(char), s, 0x21c) + 0x5c4c, anim);
    char* pl = F(GP(char), s, 0x21c);
    fn_80086358(pl + 0x5c4c, anim);
    F(S32, pl + 0x5bfc, 0x3a4) = w;
    fn_8011E288(F(GP(char), s, 0x21c) + 0x5bfc, 1);
}
// Start a reaction of the given kind on the player's reaction component (s; player at +0x21c): unless `keep`, the
// current one is ended first. Kinds 5, 6 and 0x1c play their animation with their own blend weight; kinds 4, 0x15,
// 0xd and 8 are hits (animation, move flags 0x3e8001a for 0.2 s, and the carried object at +0x64d8 is dropped).
extern "C" void fn_8011C064(char* s, int kind, int arg, int keep)
{
    if (keep == 0) fn_8011B954(s);
    F(S32, s, 0x1b4) = arg;
    float t = 0.0f;
    int anim = -1;
    F(S32, s, 0x1b0) = kind;
    int hit = 0;
    int flags = 0;
    switch (kind) {
    case 5:
        anim = 3;
        Play(s, 3, 0xf);
        fn_80115440(F(GP(char), s, 0x21c), 3, 1);
        F(S32, s, 0x1c4) = 5;
        break;
    case 6:
        anim = 0x24;
        Play(s, 0x24, 0x10);
        F(S32, s, 0x1c4) = kind;
        break;
    case 0x1c:
        anim = 0x54;
        Play(s, 0x54, 0x18);
        F(S32, s, 0x1c4) = kind;
        break;
    case 4: flags = 0x3e8001a; t = 0.2f; anim = 4; hit = 1; break;
    case 0x15: flags = 0x3e8001a; t = 0.2f; anim = 5; hit = 1; break;
    case 0xd: flags = 0x3e8001a; t = 0.2f; anim = 0x35; hit = 1; break;
    case 8: flags = 0x3e8001a; t = 0.2f; anim = 0x23; hit = 1; break;
    default: break;
    }
    if (anim != -1) Play(s, anim, 1);
    if (hit) {
        char* o = F(GP(char), F(GP(char), s, 0x21c), 0x64d8);
        if (o != 0) {
            F(S32, o, 0x5e0) = 1;
            fn_8020B34C(o);
        }
    }
    if (OGt(t, 0.0f)) {
        fn_80117BD8(F(GP(char), s, 0x21c), flags, 0x1000);
        fn_802B01D4(F(GP(char), F(GP(char), s, 0x21c), 0x80) + 0x11c, t);
    }
    F(S32, s, 0x4) = F(S32, s, 0x1b0);
}
