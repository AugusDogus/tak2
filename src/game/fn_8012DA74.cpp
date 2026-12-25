// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=0 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000,0x92000328=0xc61c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_RET=fn_80119790=1
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x5c12
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x6a00
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e01
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e02
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e04
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x4200
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x4400
// ppcdiff-run: PPC_RET=fn_80119790=0,fn_802ABEEC=0x3e03
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=1 PPC_RETF=fn_80182684=-1000.0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=1,fn_8011A730=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0x3f800000,0x92000328=0xc61c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200,fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0,0x92106754=0,0x92000328=0x461c4000 PPC_RET=fn_80119790=0,fn_802ABEEC=0x100,fn_8010F17C=1,fn_801152A8=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000000=0x92100000,0x92106364=0x92200000,0x92200000=0,0x922001fc=0x30 PPC_RET=fn_80119790=0,fn_802ABEEC=0x200 PPC_RANDDATA=0
// ppcdiff-run: --sane PPC_RET=fn_80119790=0,fn_802ABEEC=0x200
#include "port/types.h"
struct Vec3f { F32 x, y, z; };
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x1f8]; S32 state; };
struct Model { char pad[0xc]; GP(void) nodes; char pad10[0xf4]; U32 flags; };
struct Inv;
struct Player {
    char pad[0x80]; GP(Model) model; char pad84[0x18c]; S32 m210; char pad214[0xe8]; F32 cost; char pad300[0x18]; F32 m318;
    char pad31c[0x58dc]; GP(Inv) inv; char pad5bfc[0x768]; GP(Actor) held; char pad6368[0x1bc]; S32 m6524;
    char pad6528[0x22c]; F32 charge;
};
struct Mount { char pad[0x2824]; S32 on; };
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x234]; F32 next; };
extern "C" {
extern TypeId lbl_803C5E8C[];               // class id / mask
extern Clock lbl_803D525C;                  // game clock
int fn_8010F17C(Player*);                   // component active
void fn_801150F4(Player*, const char*, int, int);   // set an animation input
int fn_801152A8(Player*);                   // current stance
void fn_80115318(Player*, int);             // set stance
int fn_801187FC(Player*, int, int, int, int, int);  // start a move
void fn_80119780(Player*, int);
int fn_80119790(Player*, int);
int fn_8011A730(Inv*);
int fn_8011B0F8(Inv*, int, float);
void fn_8012D804(Ability*, int);            // change stance
float fn_80182684(Inv*, int);
int fn_802ABEEC(Model*, int);               // current animation id
}
static inline bool IsType(Actor* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }

// Stance update of a player component (s; *s = player) from the two current animation ids: a pending request
// (fn_80119790) is just acknowledged; nothing happens during the listed animations or while carrying an object of
// class lbl_803C5E8C in state 0x30. If the component is inactive, or upper animation 0x100 plays in a stance, the
// stance is cleared. Otherwise the input is polled: a charge +0x6754 above 0.55 in a stance releases it (kind 7
// when the power meter allows, else 6); else, every 0.5 s (+0x328), the quick move 0x602/0x6a00 is played.
extern "C" void fn_8012DA74(Ability* s)
{
    int a0 = (S16)fn_802ABEEC(s->pl->model, 0);
    int a1 = (S16)fn_802ABEEC(s->pl->model, 1);
    int st = fn_801152A8(s->pl);
    if (fn_80119790(s->pl, 1)) {
        fn_80119780(s->pl, 1);
        return;
    }
    if ((a0 & 0xff00) == 0x5c00) return;
    if (a0 == 0x6a00) return;
    if (a0 == 0x3e01 || a0 == 0x3e02) return;
    if (a0 == 0x3e04) return;
    if (a0 == 0x4200) return;
    if (a0 == 0x4400) return;
    if (s->pl->held && IsType(s->pl->held, lbl_803C5E8C) && s->pl->held->state == 0x30) return;
    if (!fn_8010F17C(s->pl) || (a1 == 0x100 && st != 0)) {
        fn_8012D804(s, 0);
        return;
    }
    fn_801150F4(s->pl, "grenadeType", 0x29, 0);
    if (s->pl->charge > 0.55f && st != 0) {
        s->pl->charge = 0.0f;
        if (fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->cost)) {
            fn_8011B0F8(s->pl->inv, 0, s->pl->cost);
            fn_8012D804(s, 7);
        } else {
            fn_8012D804(s, 6);
        }
    } else if (lbl_803D525C.time > s->next) {
        s->pl->charge = 0.0f;
        fn_80115318(s->pl, 6);
        fn_801187FC(s->pl, 0x602, 1, 1, 1, 1);
        fn_801187FC(s->pl, 0x6a00, 1, 1, 0, 1);
        fn_80115318(s->pl, 0);
        s->next = lbl_803D525C.time + 0.5f;
    }
}
