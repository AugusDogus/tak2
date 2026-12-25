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
#include "port/types.h"
struct Model { char p0[0xf4]; S32 bola; };
struct Bola;
struct Player {
    char p0[0x80]; GP(Model) model; char p84[0x198]; F32 health; char p220[0x10c]; S32 state; char p330[0x108];
    GP(Bola) bola; char p43c[0x5f38]; S32 f6374;
};
struct Args { GP(Model) model; GP(Player) pl; GP(S32) done; };
struct Task { GP(Args) args; };
extern "C" {
extern GP(Task) lbl_80405F20;            // current task
void fn_801150F4(Player*, const char*, int, int);
int fn_8011515C(Player*, const char*, int);
void fn_801161BC(Player*, int);
int fn_8013D230(Bola*);
void fn_801BC144(int);                   // yield
void fn_801BC1C4(void);                  // end task
}
static inline bool HasBola(Player* p) { bool r = true; if (p->model->bola == 0) r = false; return r; }
static inline void Stop(Player* p)
{
    if (HasBola(p)) {
        fn_801150F4(p, "bolaState", 0, 1);
        fn_801150F4(p, "bolaMode", 0, 1);
    }
}
// Task that keeps the player's (argument +4) prompt "bolaState" alive while the shown health (+0x21c) is 0: every
// pass it looks the prompt up again; in player state 0xb with the ability block (+0x438) idle it keeps waiting
// while +0x6374 is 1 (one yield per pass) and otherwise removes both prompts (when the model's +0xf4 is set) and
// ends; in any other case the prompts are removed (twice in the original when the block is busy) and the task
// ends at once. Finally the caller's flag (argument +8) is cleared and fn_801161BC(player, 0) runs.
extern "C" void fn_8012E6A0(void)
{
    Args* args = lbl_80405F20->args;
    Player* pl = args->pl;
    S32* done = args->done;
    int on = fn_8011515C(pl, "bolaState", 1);
    while (on && pl->health == 0.0f) {
        on = fn_8011515C(pl, "bolaState", 1);
        switch (pl->state) {
        case 0xb:
            if (fn_8013D230(pl->bola)) {
                Stop(pl);
            } else {
                if (pl->f6374 != 1) {
                    Stop(pl);
                    on = 0;
                }
                break;
            }
        default:
            Stop(pl);
            on = 0;
            continue;
        }
        fn_801BC144(1);
    }
    *done = 0;
    fn_801161BC(pl, 0);
    fn_801BC1C4();
}
