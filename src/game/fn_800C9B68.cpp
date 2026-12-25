#include "port/types.h"
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=0x24
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=0,a1+0xa50=3,a1+0x8e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=0x24
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=3
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0xc61c4000,a1+0x944=3,a1+0x8e0=0
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1,a1+0x968=0x461c4000
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=5
// ppcdiff-run: --sane PPC_POKE=a1+0x960=0,a1+0x934=4
// ppcdiff-run: PPC_POKE=a1+0x960=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
extern "C" {
struct Clock { char pad[0x20]; F32 time; };
extern Clock lbl_803D525C;               // game clock
extern F32 lbl_803D527C[];             // game time
void fn_800B65C8(char*, int);            // set state
void fn_800B6808(char*, int);            // set action
void fn_801E8AE8(char*, float);           // set speed
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8023B99C(char*, const char*);     // bone index
Vec3f fn_8023BE98(char*, int);           // node position
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
int fn_80294BF0(void*);
}
static inline void Zero(Vec3f& v) { v.x = 0.0f; v.y = 0.0f; v.z = 0.0f; }
static inline void SetY(Vec3f& v, float y) { v.y = y; }
// Variant of fn_800CA19C (stunned state of another creature kind): animations 0x1d00 (cause 0x24) / 0x1e00 with the
// dizzy effect, then 0x1f00; no hold calls; phase 5 returns to state 1.
extern "C" void fn_800C9B68(char* s)
{
    if (F(S32, s, 0x960) != 0) return;
    fn_801E8AE8(s, 0.0f);
    F(S32, s, 0xa20) = 0;
    switch (F(S32, s, 0x934)) {
    case 0:
        F(S32, s, 0x944) = F(S32, s, 0xa50);
        if (F(S32, s, 0x944) == 0x24) {
            fn_8023B8C8(s, 0x1d00, 0, 0, 0);
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            fn_800B6808(s, 1);
        } else {
            F(F32, s, 0x968) = lbl_803D527C[0] + 4.0f;
            Vec3f up;
            Zero(up);
            SetY(up, 1.0f);
            if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
            PORT_TEMP0(Vec3f, pos);
            pos = fn_8023BE98(s, fn_8023B99C(s, "head"));
            F(GP(void), s, 0x8e0) = fn_80293088("WoodyStunned", &pos, 0, 0, 0, 0, 1, 0, -1);
            fn_8023B8C8(s, 0x1e00, 0, 0, 0);
            fn_800B6808(s, 1);
        }
        break;
    case 1: {
        Clock* clock = &lbl_803D525C;
        if (!(clock->time <= F(F32, s, 0x968))) {
            if (F(S32, s, 0x944) == 0x24) {
                fn_800B6808(s, 5);
            } else {
                if (F(GP(void), s, 0x8e0) != 0) fn_80294BF0(F(GP(void), s, 0x8e0));
                fn_8023B8C8(s, 0x1f00, 0, 0, 0);
                fn_800B6808(s, 5);
                F(S32, s, 0x960) = 1;
                F(F32, s, 0x964) = clock->time;
            }
        }
        break;
    }
    case 5:
        fn_800B65C8(s, 1);
        break;
    }
}
