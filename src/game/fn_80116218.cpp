// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=15,0x9200032c=2,0x92000414=0x92500000,0x9250282c=8,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=20,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=15,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0x92600000 PPC_RET=fn_802AB650=0,fn_80083270=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0x92600000 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=0,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=8,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=1,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=1,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=9,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=2,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=2,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=7,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0 PPC_RET=fn_802AB650=3,fn_80083270=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x92000080=0x92100000,0x921000f4=0x92200000,0x80404F64=0x92300000,0x923003a0=0x92400000,0x92400004=2,0x9200032c=2,0x92000414=0x92500000,0x9250282c=3,0x923038e0=7,0x923038ec=8,0x923038f0=9,0x9230002c=0,0x92006188=0,0x9200618c=0 PPC_RET=fn_802AB650=0
// ppcdiff: vfill=1 vstk=0
#include "port/types.h"
#include "math/vec.h"
struct Probe {
    char pad[4];
    virtual void V0();
    virtual void Get(S32* out);
};
struct Channel { char pad[0x14]; S32 loop; };
struct Model { char pad[0xf0]; GP(Channel) channels[4]; };
struct State { char pad[0x282c]; S32 kind; };
struct Level { char pad[4]; S32 id; };
struct Game {
    char pad[0x2c];
    GP(char) water;
    char p30[0x3a0 - 0x30];
    GP(Level) level;
    char p3a4[0x38e0 - 0x3a4];
    S32 kind0, x38e4, x38e8, kind1, kind2;
};
struct Player {
    char pad[0x34];
    Vec3f pos;
    char p40[0x40];
    GP(Model) model;
    char p84[0x32c - 0x84];
    S32 state;
    char p330[0x3bc - 0x330];
    GP(Probe) probe;
    char p3c0[0x40c - 0x3c0];
    GP(State) states[12];
    char p43c[0x6188 - 0x43c];
    GP(void) fxA; GP(void) fxB;
};
extern "C" {
extern GP(Game) lbl_80404F64;
int fn_80083270(char* o, Vec3f p);
void fn_8028741C(void*, int);
int fn_802AB650(void*, int);
}
// Decide whether animation channel `ch` of a player may loop: cleared first; in levels 0xf and 0x14 it is allowed
// when the probe is on and the current state's kind is the game's kind1 or kind0; elsewhere by the channel's blend
// slot: slot 0 for kind0 unless the water test says 1 (when not allowed the two effects are stopped), slot 1 for
// kind1, slot 2 for kind2.
extern "C" void fn_80116218(Player* pl, int ch)
{
    pl->model->channels[ch]->loop = 0;
    int slot = fn_802AB650(pl->model, ch);
    if (lbl_80404F64->level->id == 0xf || lbl_80404F64->level->id == 0x14) {
        S32 on;
        pl->probe->Get(&on);
        if (on) {
            if (pl->states[pl->state]->kind == lbl_80404F64->kind1 || pl->states[pl->state]->kind == lbl_80404F64->kind0)
                pl->model->channels[ch]->loop = 1;
        }
        return;
    }
    switch (slot) {
    case 0:
        if (pl->states[pl->state]->kind == lbl_80404F64->kind0) {
            if (!lbl_80404F64->water || fn_80083270(lbl_80404F64->water, pl->pos) != 1)
                pl->model->channels[ch]->loop = 1;
        }
        if (!pl->model->channels[ch]->loop) {
            if (pl->fxA) fn_8028741C(pl->fxA, 0);
            if (pl->fxB) fn_8028741C(pl->fxB, 0);
        }
        break;
    case 1:
        if (pl->states[pl->state]->kind == lbl_80404F64->kind1) pl->model->channels[ch]->loop = 1;
        break;
    case 2:
        if (pl->states[pl->state]->kind == lbl_80404F64->kind2) pl->model->channels[ch]->loop = 1;
        break;
    }
}
