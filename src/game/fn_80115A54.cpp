#include "port/types.h"
struct Player;
extern "C" {
extern char gEvents[];              // message hub
void fn_8010F108(Player*, int);
int CAvatar_StartAnimation(Player*, int, int, int, int, int);   // start a move
void fn_80119448(Player*);
int fn_8012A23C(void*);                  // riding a carrier
int fn_8013D230(void*);
int fn_80152B88(void*);
void CEventDispatcher_Send(void*, int, void*, void*, void*);  // send a message
}
struct Player {
    char pad[0x210];
    S32 healthClass;
    char p214[0x21c - 0x214];
    F32 health, maxHealth, invulnerable;
    char p228[0x32c - 0x228];
    S32 state;
    char p330[0x40c - 0x330];
    GP(void) states[13];
    char p440[0x43b4 - 0x440];
    char carry[4];
};
static inline float Max(float a, float b) { if (!(a <= b)) return a; return b; }
static inline void Die(Player* pl) { CEventDispatcher_Send(gEvents, 0xa0096, 0, pl, 0); }
// Set the player's health (+0x21c) to h: while +0x224 is non-zero a value lower than the
// current one is ignored; it is capped at the maximum +0x220, kept at 0.05 or more in state 0xb with an active
// shield, and values under 0.01 count as 0. The health class +0x210 follows (0 full, 1 above 0.2, 2 above 0); at 0
// the player dies once: the death message 0xa0096 is sent and the death move started (0x7600 in state 8 with
// mode 3, else 0), +0x210 = 3.
extern "C" void fn_80115A54(Player* pl, float h)
{
    if (pl->invulnerable != 0.0f && h < pl->health) return;
    pl->health = h;
    if (!(h <= pl->maxHealth)) pl->health = pl->maxHealth;
    if (pl->state == 0xb && fn_8013D230(pl->states[11]) == 1) pl->health = Max(0.05f, pl->health);
    if (!(pl->health >= 0.01f)) pl->health = 0.0f;
    if (pl->health >= 1.0f) {
        pl->healthClass = 0;
    } else if (!(pl->health <= 0.2f)) {
        pl->healthClass = 1;
    } else if (!(pl->health <= 0.0f)) {
        pl->healthClass = 2;
    } else if (pl->healthClass != 3) {
        bool carried = false;
        if (pl->state == 4 && fn_8012A23C(pl->states[4])) carried = true;
        fn_8010F108(pl, 0);
        if (carried) {
            CEventDispatcher_Send(gEvents, 0xa0096, 0, pl, 0);
            CAvatar_StartAnimation(pl, 0, 1, 1, 0, 1);
        } else if (pl->state == 8 && fn_80152B88(pl->carry) == 3) {
            CAvatar_StartAnimation(pl, 0x7600, 1, 1, 0, 1);
            CEventDispatcher_Send(gEvents, 0xa0096, 0, pl, 0);
        } else {
            CAvatar_StartAnimation(pl, 0, 1, 1, 0, 1);
            CEventDispatcher_Send(gEvents, 0xa0096, 0, pl, 0);
        }
        pl->healthClass = 3;
        fn_80119448(pl);
    }
}
