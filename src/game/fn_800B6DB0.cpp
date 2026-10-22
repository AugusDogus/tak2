#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9,a1+0x928=5 PPC_RET=fn_802ABEEC=0x1200
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9,a1+0x928=0x1a,a1+0x8dc=0 PPC_RET=fn_802ABEEC=0x1200
// ppcdiff-run: --sane PPC_POKE=a1+0x824=9,a1+0x928=0x12 PPC_RET=fn_802ABEEC=0x1201
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x928=5,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x928=5,a1+0x934=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=6,a1+0x928=5,a1+0x934=2
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0xd
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x1e,a1+0x8e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x10 PPC_RET=fn_800B78E0=1
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x11 PPC_RET=fn_800B78E0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=6
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x18
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x19
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=0x13
// ppcdiff-run: --sane PPC_POKE=a1+0x824=1,a1+0x928=7
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];              // message hub
extern char lbl_8035BF70[];              // sound name
extern char lbl_80354894[];              // effect name
int fn_800B78E0(char*);
void fn_800D0928(char*);
void fn_801C0BFC(char*, Vec3f*, int);    // sound at position
void fn_801CA6EC(void*, int, void*, void*, void*);   // post a message
void fn_8023AF58(void*, float);
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);   // spawn effect
int fn_80294BF0(void*);
int fn_802ABEEC(char*, int);             // current animation id
}
// First reaction test of the creature's hit handler: returns 1 when the hit is absorbed by the current state
// (+0x928). A grabbing creature (stance 9, animation 0x1200) first drops its grab effect (+0x8dc). State 5 absorbs
// (a shell in stance 6, phase 1 / 5, also breaks: sound, effect, animation reset); 6, 0x18, 0x19 absorb; 0x1a
// absorbs and loses 0.1 of +0x830; 0x10 / 0x11 ask fn_800B78E0; 0xd / 0x1e free the stun effect (+0x8e0);
// 0x12 posts message 0x800d2.
extern "C" int fn_800B6DB0(char* s)
{
    if (F(S32, s, 0x824) == 9 && (S16)fn_802ABEEC(F(GP(char), s, 0x80), 0) == 0x1200 && F(GP(void), s, 0x8dc) != 0) {
        fn_80294BF0(F(GP(void), s, 0x8dc));
        F(GP(void), s, 0x8dc) = 0;
    }
    switch (F(S32, s, 0x928)) {
    case 5:
        if (F(S32, s, 0x824) == 6 && (F(S32, s, 0x934) == 5 || F(S32, s, 0x934) == 1)) {
            fn_800D0928(s);
            fn_801C0BFC(lbl_8035BF70, (Vec3f*)(s + 0x34), 0);
            fn_8028D774(lbl_80354894, (Vec3f*)(s + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
            fn_8023AF58(s, 0.0f);
        }
        return 1;
    case 0x1a:
        F(F32, s, 0x830) -= 0.1f;
        return 1;
    case 0xd:
    case 0x1e:
        if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
        return 0;
    case 0x10:
    case 0x11:
        if (fn_800B78E0(s) != 0) return 1;
        return 0;
    case 6:
    case 0x18:
    case 0x19:
        return 1;
    case 0x12:
        fn_801CA6EC(lbl_803D5340, 0x800d2, 0, s, 0);
        return 0;
    }
    return 0;
}
