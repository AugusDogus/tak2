// ppcdiff-run: PPC_ARGS=a3=1 PPC_POKE=a1+0x1b0=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=1 PPC_POKE=0x920001b0=2,0x920001a4=0x92100000,0x921001a0=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a3=1 PPC_POKE=0x920001b0=2,0x920001a4=0x92100000,0x921001a0=0
// ppcdiff-run: PPC_ARGS=a3=0
#include "port/types.h"
struct Slot { S32 amount, flags, max; };
struct Rec { U32 flags; char pad4[0xcc]; };
struct Inv {
    char pad0[0x18];
    Slot slots[30];
    char pad180[0xc];
    Slot powers[2];
    GP(Rec) recs;
    char pad1a8[8];
    S32 m1b0, m1b4, m1b8, m1bc, m1c0, m1c4, m1c8, m1cc;
    char pad1d0[0x10];
    S32 m1e0;
    char pad1e4[0x2c];
    S32 m210, m214;
};
struct Save {
    S32 m0, m4, m8, mc;
    Slot slots[30];
    char pad178[0xc];
    Slot powers[2];
    S32 m19c, m1a0, m1a4, m1a8, m1ac, m1b0, m1b4;
};
extern "C" {
int fn_8011B814(Inv*, int, int);
int fn_8011B8B0(Inv*, int);
int fn_8011C6E4(Inv*);
}
// Checkpoint sync of the player's reaction component (s): saving stores the 29 12-byte channel records (+0x24),
// the record at +0x198 and the state words into buf (a looping current reaction, flag 2 of its definition, is
// paused around the copy); loading restores them with the current reaction cleared (+0x1b0 = 0, +0x1e0 = 1,
// +0x1c8/+0x1cc = 0). The component is then refreshed.
extern "C" void fn_8011C704(Inv* s, Save* buf, int save)
{
    int i;
    if (save) {
        int cur = s->m1b0;
        int paused = 0;
        if (cur && (s->recs[cur].flags & 2)) {
            paused = 1;
            fn_8011B8B0(s, 0);
        }
        for (i = 1; i < 30; i++) buf->slots[i] = s->slots[i];
        for (i = 1; i < 2; i++) buf->powers[i] = s->powers[i];
        buf->m0 = s->m1b0;
        buf->m4 = s->m1b8;
        buf->m8 = s->m1c0;
        buf->mc = s->m1c4;
        buf->m19c = s->m1b4;
        buf->m1a0 = s->m1bc;
        buf->m1a4 = s->m1c8;
        buf->m1a8 = s->m1cc;
        buf->m1ac = s->m1e0;
        buf->m1b0 = s->m210;
        buf->m1b4 = s->m214;
        if (paused) fn_8011B814(s, cur, 0);
    } else {
        for (i = 1; i < 30; i++) s->slots[i] = buf->slots[i];
        for (i = 1; i < 2; i++) s->powers[i] = buf->powers[i];
        s->m1b8 = buf->m4;
        s->m1c0 = buf->m8;
        s->m1c4 = buf->mc;
        s->m1bc = buf->m1a0;
        s->m1c8 = 0;
        s->m1cc = 0;
        s->m1e0 = 1;
        s->m210 = buf->m1b0;
        s->m214 = buf->m1b4;
        s->m1b0 = 0;
    }
    fn_8011C6E4(s);
}
