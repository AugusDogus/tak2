// ppcdiff-run: PPC_ARGS=a4=0x57
// ppcdiff-run: PPC_ARGS=a4=0x59
// ppcdiff-run: PPC_ARGS=a4=0x58
// ppcdiff-run: PPC_ARGS=a4=0x45 PPC_RET=fn_8017D1F4=0
// ppcdiff-run: PPC_ARGS=a4=0x45 PPC_RET=fn_8017D1F4=1 PPC_POKE=a1+0x16c=0
// ppcdiff-run: PPC_ARGS=a4=0x5a PPC_RET=fn_8017D1F4=1 PPC_POKE=a1+0x16c=1,a1+0x18c=0x49
// ppcdiff-run: PPC_ARGS=a4=0x5a PPC_RET=fn_8017D1F4=1 PPC_POKE=a1+0x16c=1,a1+0x18c=0x5c
// ppcdiff-run: PPC_ARGS=a4=0x45 PPC_RET=fn_8017D1F4=1 PPC_POKE=a1+0x16c=1,a1+0x18c=0x5d
// ppcdiff-run: PPC_ARGS=a4=0x46
// ppcdiff-run: PPC_ARGS=a4=0x5b
// ppcdiff-run: PPC_ARGS=a4=0x10
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern const F32 lbl_80366240[];      // 4
extern char lbl_80366218[], lbl_80366228[];     // sound names
extern char lbl_80354314[], lbl_80354394[], lbl_803543D0[];     // effect names
void fn_80115880(void*, float);          // hurt the player
void fn_8017C720(char*);
void fn_8017CD7C(char*);
int fn_8017D1F4(char*);
void fn_8017D260(char*);
void fn_801C0BA4(const char*, char*, void*);    // sound on an object
void* fn_80293088(const char* name, Vec3f* pos, void*, Vec3f*, int, int, int, int, int);   // in a2=3
}
// Hit handler of the ride state (s; *s = player). Kinds 0x57/0x59 clear +0x164 and end the current stage effect
// (returns 0); kind 0x58 passes the damage on to the player (1). Kinds 0x45/0x5a, when the ride can be damaged,
// mark the hit handled, play the hit sound and advance the damage stage (+0x18c: none -> 0x49 -> 0x5c -> 0x5d, each
// with its own smoke effect attached at s+0x178 and the player's +0x6374 set to 3/4/5; the last one also starts
// the alarm sound +0x19c), then refresh the state (1). Anything else just ends the stage effect (0).
extern "C" int fn_8017CFAC(char* s, int a, int b, int kind, int c, float f, float amount, U32* flags)
{
    switch (kind) {
    case 0x57:
    case 0x59:
        F(S32, s, 0x164) = 0;
        fn_8017CD7C(s);
        return 0;
    case 0x58:
        fn_80115880(F(GP(void), s, 0), amount);
        return 1;
    case 0x45:
    case 0x5a:
        if (fn_8017D1F4(s) == 0) break;
        *flags = *flags | 1;
        fn_801C0BA4(lbl_80366218, F(GP(char), s, 0), 0);
        if (F(S32, s, 0x16c) == 0) {
            F(GP(void), s, 0x174) =
                fn_80293088(lbl_80354314, (Vec3f*)(s + 0x178), F(GP(char), s, 0) + 0x64, 0, 0, 0, 0, 0, -1);
            F(F32, s, 0x188) = lbl_80366240[0];
            F(S32, s, 0x18c) = 0x49;
            F(S32, s, 0x16c) = 1;
            F(S32, s, 0x194) = 1;
            F(S32, F(GP(char), s, 0), 0x6374) = 3;
            fn_8017D260(s);
        } else if (F(S32, s, 0x18c) == 0x49) {
            fn_8017CD7C(s);
            F(GP(void), s, 0x174) =
                fn_80293088(lbl_80354394, (Vec3f*)(s + 0x178), F(GP(char), s, 0) + 0x64, 0, 0, 0, 0, 0, -1);
            F(S32, s, 0x18c) = 0x5c;
            F(S32, s, 0x16c) = 1;
            F(S32, s, 0x194) = 1;
            F(S32, F(GP(char), s, 0), 0x6374) = 4;
            fn_8017D260(s);
        } else if (F(S32, s, 0x18c) == 0x5c) {
            fn_8017CD7C(s);
            F(GP(void), s, 0x174) =
                fn_80293088(lbl_803543D0, (Vec3f*)(s + 0x178), F(GP(char), s, 0) + 0x64, 0, 0, 0, 0, 0, -1);
            F(S32, s, 0x18c) = 0x5d;
            F(S32, s, 0x16c) = 1;
            F(S32, s, 0x194) = 1;
            F(S32, F(GP(char), s, 0), 0x6374) = 5;
            fn_801C0BA4(lbl_80366228, F(GP(char), s, 0), s + 0x19c);
            fn_8017D260(s);
        }
        fn_8017C720(s);
        return 1;
    default:
        break;
    }
    fn_8017CD7C(s);
    return 0;
}
