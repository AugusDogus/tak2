// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=0,0x92200500=0,0x9220008c=1,0x92200090=5,0x92200080=0x92300000,0x92300104=0 PPC_AFTER=fn_801BC144#2:0x92200500=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=0,0x92200500=0,0x9220008c=1,0x92200090=5,0x92200080=0x92300000,0x92300104=0x20 PPC_AFTER=fn_801BC144#1:0x92200500=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=0,0x92200500=0,0x9220008c=1,0x92200090=0
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=0,0x92200500=1,0x9220008c=0,0x92200080=0x92300000,0x92300104=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100000=0x92200000,0x92200538=0,0x92200500=1,0x9220008c=0,0x92200080=0x92300000,0x92300104=0x20
// ppcdiff-plain: off the task context chain (lbl_80405F20) is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern GP(GP(char)) lbl_80405F20;        // current task (its argument block at +0)
void fn_801BC144(int);                   // yield
void fn_801BC1C4(void);                  // end task
void fn_8020B4F8(void*);                 // stop the animation blend
void fn_802066D8(void* o, float f);      // set the animation speed
}
// The player has landed: standing on something (+0x8c) with no more fall frames (+0x90 <= 0).
static inline bool Landed(char* pl)
{
    bool r = false;
    if (F(S32, pl, 0x8c) != 0 && !(F(S32, pl, 0x90) > 0)) r = true;
    return r;
}
// Owns .rodata 0x80362FB8-0x80362FC4 (-9.8, 0, 0.02): the literals are used only here.
// Knock-back task: the argument block holds the player (+0) and a launch velocity (+4). Unless the player is already
// in state 1, the velocity is applied and the task yields until the player is interrupted (+0x500) or has landed;
// if it was the interruption, gravity (+0x534) is restored to -9.8, or, when the model's +0x104 has bit 0x20, the
// vertical velocity is zeroed and the player lifted by 0.02 with gravity 0; the horizontal velocity is cleared and
// the animation stopped (speed 0). The task then ends.
extern "C" void fn_80142464(void)
{
    char* args = lbl_80405F20[0];
    char* pl = F(GP(char), args, 0);
    Vec3f v(F(F32, args, 4), F(F32, args, 8), F(F32, args, 0xc));
    if (F(S32, pl, 0x538) == 1) {
        fn_801BC1C4();
        return;
    }
    Vec3f* vel = &F(Vec3f, pl, 0x64);
    *vel = v;
    while (F(S32, pl, 0x500) == 0 && !Landed(pl)) fn_801BC144(0);
    if (!Landed(pl)) {
        if (!(F(U32, F(GP(char), pl, 0x80), 0x104) & 0x20)) {
            F(F32, pl, 0x534) = -9.8f;
        } else {
            Vec3f* pos = &F(Vec3f, pl, 0x34);
            vel->y = 0.0f;
            pos->y += 0.02f;
            F(F32, pl, 0x534) = 0.0f;
        }
        vel->x = 0.0f;
        vel->z = 0.0f;
        fn_8020B4F8(pl);
        fn_802066D8(pl, 0.0f);
    }
    fn_801BC1C4();
}
