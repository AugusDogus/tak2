// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=0,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=1,a1+0x3c=0xc0000000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=1,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=1,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=0xffffffff PPC_POKE=a1+0x1e0=0,a1+0x1c8=2,a1+0x1cc=1,a1+0x3c=0x4f800000 PPC_RET=fn_8011ABCC=2,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=0,a1+0x1c8=0,a1+0x1cc=0,a1+0x3c=0x7fc00000 PPC_RET=fn_8011ABCC=0,fn_8011ABD4=0 PPC_AFTER=fn_8011ABCC:a3+0=0;fn_8011ABD4:a3+0=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1e0=1,a1+0x1c8=0,a1+0x1cc=1,a1+0x3c=0x40400000 PPC_RET=fn_8011ABCC=1,fn_8011ABD4=1 PPC_AFTER=fn_8011ABCC:a3+0=1;fn_8011ABD4:a3+0=0 PPC_FEWVALS=3
#include "port/types.h"
struct Slot { F32 amount; U32 flags; S32 x; };
struct Player { char p0[0x60fc]; S32 slot; };
struct Inv {
    char p0[0x10]; F32 showTime; char p14[4]; Slot slots[33]; GP(char) recs; char p1a8[0x20];
    S32 selA, selB; char p1d0[0x10]; S32 rowA; char p1e4[0x38]; GP(Player) owner;
};
struct Entry { S32 w0; S32 frame; F32 count; };
extern "C" {
extern Entry lbl_80377EAC[], lbl_80377EB8[];    // item table, and the same table from its second entry
extern S32 lbl_80376758[];
extern GP(char) lbl_80405110[1];         // item messages (small data)
extern GP(char) lbl_80405114[2];         // the same from the second one
void fn_8004FADC(Player*, int slot, int item, int count, int show);
void fn_8004FD88(Player*, int slot, int frame, int count, const char* msg, int rotate);
int fn_8011ABCC(Inv*, int, S32*);       // in a3=1 out a3=1
int fn_8011ABD4(Inv*, int, S32*);       // in a3=1 out a3=1
void fn_801C09A4(const char*, int, float, float);     // play a sound
}
// Item selection step of the player's inventory wheel (s; dir < 0 = previous). Two item rows are tried, the row in
// use first (s+0x1e0), falling over to the other when the first has nothing or reports "wrapped"; a change of the
// selection (s+0x1c8 / s+0x1cc) plays the step sound, and a selection shows its icon, message and count on the
// player's HUD slot (s+0x21c -> +0x60fc) for 5 seconds (s+0x10). Returns whether anything is selected.
extern "C" int fn_8011A8E0(Inv* s, int dir)
{
    PORT_TEMP0(S32, wrapped);
    wrapped = 0;
    int a, b;
    if (s->rowA) {
        a = fn_8011ABCC(s, dir, &wrapped);
        if (!a || wrapped) {
            s->rowA = 0;
            b = fn_8011ABD4(s, dir, &wrapped);
            if (b) a = 0;
        } else {
            b = 0;
        }
    } else {
        b = fn_8011ABD4(s, dir, &wrapped);
        if (!b || wrapped) {
            s->rowA = 1;
            a = fn_8011ABCC(s, dir, &wrapped);
            if (a) b = 0;
        } else {
            a = 0;
        }
    }
    if (a != s->selA || b != s->selB) {
        if (dir < 0)
            fn_801C09A4("menu_left", 0, 0.8f, 0.0f);
        else
            fn_801C09A4("menu_right", 0, 0.8f, 0.0f);
    }
    s->selB = b;
    s->selA = a;
    if (b) {
        fn_8004FD88(s->owner, s->owner->slot, lbl_80377EB8[b].frame, (U32)lbl_80377EB8[b].count, lbl_80405114[s->selB], 0);
        fn_8004FADC(s->owner, s->owner->slot, lbl_80376758[0], (U32)s->slots[3].amount, 1);
        s->showTime = 5.0f;
    } else if (a) {
        fn_8004FD88(s->owner, s->owner->slot, lbl_80377EAC[a].frame, (U32)lbl_80377EAC[a].count, lbl_80405110[s->selA], 0);
        fn_8004FADC(s->owner, s->owner->slot, lbl_80376758[0], (U32)s->slots[3].amount, 1);
        s->showTime = 5.0f;
    }
    int any = 0;
    if (b || a) any = 1;
    return any;
}
