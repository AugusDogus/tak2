// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=2,0x92003a0c=0x92200000,0x80404F64=0x92000000,0x9226cf28=0 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=0,0x92300034=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=1
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=1,0x92300028=0,0x9230002c=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=1,0x92300028=1,0x92300038=0,0x9230003c=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=1,0x92300028=1,0x92300038=1,0x92300040=0,0x92300044=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: --sane PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=1,0x92300028=1,0x92300038=1,0x92300040=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
// ppcdiff-run: PPC_FEWVALS=3 PPC_POKE=0x80404F64=0x92000000,0x920003a0=0x92100000,0x92100010=1,0x92003a0c=0x92200000,0x9226cf28=0,0x92300030=0,0x92300034=1 PPC_VRET=0x92300000 PPC_RET=fn_800F1FC8=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_800F1FC8(int);                          // a pause menu is already up for this screen
void fn_801CA8D4(void*, int, void*, void*);    // post a message
extern char lbl_803D5340[];                    // message dispatcher
extern GP(char) lbl_80404F64;                  // game globals
}
struct Pads { VS8(p) virtual void p8(); virtual void p9(); virtual char* Get(int i); };
extern Pads* lbl_804055C4;                     // controller manager
// A button's "just pressed" state: not held, state 1.
static inline int Pressed(void* s, int off) {
    int r = 0;
    if (!F(S32, s, off)) r = F(S32, s, off + 4) == 1;
    return r;
}
// Pause poll of a HUD screen (s): for every player (count at +0x10 of the globals' +0x3a0), when one of the four
// pause-capable buttons (+0x30, +0x28, +0x38, +0x40 of its pad) was just pressed, no cutscene is running
// (+0x6cf28 of the level block at +0x388c) and no pause menu is up for the screen (+0x10), the screen is flagged
// paused (+8) and message 0x80126 is posted.
extern "C" void fn_800EE5C8(char* s)
{
    for (S32 i = 0; i < F(S32, F(GP(char), lbl_80404F64, 0x3a0), 0x10); i++) {
        char* pad = lbl_804055C4->Get(i);
        if (Pressed(pad, 0x30) || Pressed(pad, 0x28) || Pressed(pad, 0x38) || Pressed(pad, 0x40)) {
            if (F(S32, F(GP(char), lbl_80404F64, 0x388c), 0x6cf28) == 0 && fn_800F1FC8(F(S32, s, 0x10)) == 0) {
                F(S32, s, 8) = 1;
                fn_801CA8D4(lbl_803D5340, 0x80126, 0, 0);
            }
        }
    }
}
