// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000 PPC_RET=fn_8011515C=0
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0x3f800000 PPC_RET=fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=0xb,0x92206374=1 PPC_RET=fn_8013D230=0 PPC_RETSEQ=fn_8011515C=1/1/1/1/0
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=0xb,0x92206374=0,0x92200080=0x92400000,0x924000f4=1 PPC_RET=fn_8013D230=0,fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=0xb,0x92206374=0,0x92200080=0x92400000,0x924000f4=0 PPC_RET=fn_8013D230=0,fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=0xb,0x92200080=0x92400000,0x924000f4=1 PPC_RET=fn_8013D230=1,fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=0xb,0x92200080=0x92400000,0x924000f4=0 PPC_RET=fn_8013D230=1,fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=3,0x92200080=0x92400000,0x924000f4=1 PPC_RET=fn_8011515C=1
// ppcdiff-run: --sane PPC_POKE=0x80405F20=0x92000000,0x92000000=0x92100000,0x92100004=0x92200000,0x92100008=0x92300000,0x9220021c=0,0x9220032c=3,0x92200080=0x92400000,0x924000f4=0 PPC_RET=fn_8011515C=1
// ppcdiff-plain: off the task context chain (lbl_80405F20) is random
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern GP(GP(char)) lbl_80405F20;        // current task (its argument block at +0)
extern char lbl_8035FAA4[], lbl_8035FAB0[];     // prompt names
void fn_801150F4(char*, const char*, int, int);
void* fn_8011515C(void*, const char*, int);
void fn_801161BC(char*, int);
int fn_8013D230(void*);
void fn_801BC144(int);                   // yield
void fn_801BC1C4(void);                  // end task
}
static inline void Stop(char* pl)
{
    if (F(S32, F(GP(char), pl, 0x80), 0xf4) != 0) {
        fn_801150F4(pl, lbl_8035FAA4, 0, 1);
        fn_801150F4(pl, lbl_8035FAB0, 0, 1);
    }
}
// Task that keeps the player's (argument +4) prompt lbl_8035FAA4 alive while the shown health (+0x21c) is 0: every
// pass it looks the prompt up again; in player state 0xb with the ability block (+0x438) idle it keeps waiting
// while +0x6374 is 1 (one yield per pass) and otherwise removes both prompts (when the model's +0xf4 is set) and
// ends; in any other case the prompts are removed (twice in the original when the block is busy) and the task
// ends at once. Finally the caller's flag (argument +8) is cleared and fn_801161BC(player, 0) runs.
extern "C" void fn_8012E6A0(void)
{
    char* args = lbl_80405F20[0];
    char* pl = F(GP(char), args, 4);
    GP(S32) done = F(GP(S32), args, 8);
    if (fn_8011515C(pl, lbl_8035FAA4, 1) != 0 && F(F32, pl, 0x21c) == 0.0f) {
        void* h;
        do {
            h = fn_8011515C(pl, lbl_8035FAA4, 1);
            bool wait = false;
            if (F(S32, pl, 0x32c) == 0xb) {
                if (fn_8013D230(F(GP(void), pl, 0x438)) != 0) {
                    Stop(pl);
                    Stop(pl);
                    h = 0;
                } else {
                    if (F(S32, pl, 0x6374) != 1) {
                        Stop(pl);
                        h = 0;
                    }
                    wait = true;
                }
            } else {
                Stop(pl);
                h = 0;
            }
            if (wait) fn_801BC144(1);
        } while (h != 0 && F(F32, pl, 0x21c) == 0.0f);
    }
    *done = 0;
    fn_801161BC(pl, 0);
    fn_801BC1C4();
}
