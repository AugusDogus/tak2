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
void CActor_SetAnimScriptVarInt(Player*, const char*, int, int);
int AvatarGetScriptVarInt(Player*, const char*, int);
void AvatarStopLoopSfx(Player*, int);
int fn_8013D230(Bola*);
void fn_801BC144(int);                   // yield
void Task__Exit(void);                  // end task
}
static inline bool HasBola(Player* p) { bool r = true; if (p->model->bola == 0) r = false; return r; }
static inline void Stop(Player* p)
{
    if (HasBola(p)) {
        CActor_SetAnimScriptVarInt(p, "bolaState", 0, 1);
        CActor_SetAnimScriptVarInt(p, "bolaMode", 0, 1);
    }
}
// Task that keeps the player's (argument +4) prompt "bolaState" alive while the shown health (+0x21c) is 0: every
// pass it looks the prompt up again; in player state 0xb with the ability block (+0x438) idle it keeps waiting
// while +0x6374 is 1 (one yield per pass) and otherwise removes both prompts (when the model's +0xf4 is set) and
// ends; in any other case the prompts are removed (twice in the original when the block is busy) and the task
// ends at once. Finally the caller's flag (argument +8) is cleared and AvatarStopLoopSfx(player, 0) runs.
extern "C" void fn_8012E6A0(void)
{
    Args* args = lbl_80405F20->args;
    Player* pl = args->pl;
    S32* done = args->done;
    int on = AvatarGetScriptVarInt(pl, "bolaState", 1);
    while (on && pl->health == 0.0f) {
        on = AvatarGetScriptVarInt(pl, "bolaState", 1);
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
    AvatarStopLoopSfx(pl, 0);
    Task__Exit();
}
