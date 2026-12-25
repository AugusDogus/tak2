// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x1c4=0
// ppcdiff-run: --sane PPC_ARGS=a2=1 PPC_POKE=a1+0x1c4=0x40000000
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x1c4=0x40000001
// ppcdiff-run: --sane PPC_ARGS=a2=0 PPC_POKE=a1+0x1c4=0x80000001
#include "port/types.h"
struct Mode;
struct CamRec { char p0[0x84]; S32 hold; char p88[0x58]; };   // 0xe0 bytes per player
extern "C" {
extern CamRec* lbl_8040572C;             // camera table
void fn_800FE714(Mode*, int, float, float);
void fn_800FE834(Mode*, int, float);
void fn_800FE91C(Mode*, int, float);
Mode* fn_8021467C(void*, int);           // camera mode object by id
}
struct Mode { char p0[0x160]; F32 f160; F32 f164; F32 f168; };
struct Cam { char p0[0x70]; char modes[1]; };
struct Player { char p0[0x5bc4]; GP(Cam) cam; char p5bc8[0x60fc - 0x5bc8]; S32 index; };
struct State {
    GP(Player) player;
    char p4[0x198];
    F32 saved19c, saved1a0, saved1a4;
    char p1a8[0x1c];
    U32 flags;
    int Tuned() const { return (flags >> 30) & 1; }
};
// Switches the close-up camera tuning of a player state (s; owner at +0) on or off (flag 0x40000000 of +0x1c4).
// On: the follow mode's (0xa) three settings (+0x160, +0x164, +0x168) are saved in +0x19c.. and replaced by -5 and
// 3. Off: they are restored. The player's camera record (+0x84) is held at 1 during the change.
extern "C" void fn_8015DD10(State* s, int on)
{
    Mode* m;
    if (on && !s->Tuned()) {
        lbl_8040572C[s->player->index].hold = 1;
        m = fn_8021467C(s->player->cam->modes, 0xa);
        s->saved19c = m->f160;
        s->saved1a0 = m->f164;
        s->saved1a4 = m->f168;
        fn_800FE714(m, 0, -5.0f, 3.39e38f);
        fn_800FE834(m, 0, 3.0f);
        lbl_8040572C[s->player->index].hold = 0;
        s->flags |= 0x40000000;
    } else if (s->Tuned() && !on) {
        lbl_8040572C[s->player->index].hold = 1;
        m = fn_8021467C(s->player->cam->modes, 0xa);
        fn_800FE714(m, 0, s->saved19c, 3.39e38f);
        fn_800FE834(m, 0, s->saved1a0);
        fn_800FE91C(m, 0, s->saved1a4);
        lbl_8040572C[s->player->index].hold = 0;
        s->flags &= ~0x40000000;
    }
}
