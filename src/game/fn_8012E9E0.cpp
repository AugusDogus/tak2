// ppcdiff-run: --sane PPC_RET=fn_8011A730=0
// ppcdiff-run: --sane PPC_RET=fn_8011A730=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=1 PPC_CMPVALS=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=2
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=0,0x921028c0=0,0x920002f0=0xffffffff
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92102850=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=1,0x8040641C=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=1,0x8040641C=0xbf800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=1,0x9210210c=0x92400000,0x92400080=0x92500000,0x92500104=2,0x8040641C=0x3f800000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0,0x80404F64=0x92200000,0x922003a0=0x92300000,0x92300004=0x29,0x92102144=0
#include "port/types.h"
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct Model { char pad[0x104]; U32 flags; };
struct Actor { char pad[0x80]; GP(Model) model; };
struct Inv;
struct Player { char pad[0x2ec]; F32 m2ec; char pad2f0[0x7c]; F32 yaw; char pad370[0x5888]; GP(Inv) inv; };
struct Helper {
    char pad[0x154]; GP(Actor) actor; char pad158[0x34]; S32 on;
    int Flag() { if (!on) return 0; return actor->model->flags & 1; }
};
struct Mount {
    char pad[0x128]; char cur[8]; char a130[0x144]; char a274[0x2f4]; char a568[0x3c]; char a5a4[0x2c]; F32 m5d0;
    char pad5d4[0x19e4]; Helper helper; char pad2148[0x6dc]; S32 on; char pad2828[0x28]; S32 m2850; char pad2854[0x6c]; S32 m28c0;
    int Plain() { return on && !m2850; }
};
struct Ability {
    GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x1f8]; F32 m2ec; S32 m2f0; char pad2f4[0xc];
    F32 hist[3]; char pad30c[0x10]; S32 m31c;
};
struct Level { char pad[4]; S32 id; };
struct Game { char pad[0x3a0]; GP(Level) level; };
extern "C" {
extern GP(Game) lbl_80404F64;
extern Clock lbl_803D525C;               // game clock
extern F32 lbl_8040641C;
int fn_8011A730(Inv*);
void fn_8012BB9C(Ability*, S32 alt);
void fn_8012BEFC(Ability*);
void fn_801307F8(Mount*);
void fn_80131CCC(Mount*);
void fn_80140B64(char*, char*);
void fn_80140BC0(char*, char*);
float fn_80182684(Inv*, int);
}
static inline bool HasPower(Player* p, float cost) { return fn_80182684(p->inv, 0x14) >= cost; }
// Per-frame update of a player ability block (s; owner at +0, player state block at +0xf0): runs the block's
// step, shifts the heading history (+0x300 -> +0x304 -> +0x308) and picks the powered or the plain pair of hand
// anchors depending on the meter (+0x5bf8 active and at least the owner's +0x2ec of energy). On a plain surface
// (+0x2824 set, +0x2850 clear) the request +0x31c is cleared and, while drawing (+0x28c0), the grace counter +0x2f0
// is held at 2 until +0x2ec + +0x5d0 has passed; otherwise it counts down and fn_8012BB9C(s, 0) fires when it
// drops below 0. In level 0x29 an active helper (state +0x1fb8) triggers fn_801307F8 unless lbl_8040641C is -1.
extern "C" void fn_8012E9E0(Ability* s)
{
    fn_80131CCC(s->mount);
    fn_8012BEFC(s);
    s->hist[2] = s->hist[1];
    s->hist[1] = s->hist[0];
    s->hist[0] = s->pl->yaw;
    if (fn_8011A730(s->pl->inv) && HasPower(s->pl, s->pl->m2ec)) {
        fn_80140B64(s->mount->cur, s->mount->a274);
        fn_80140BC0(s->mount->cur, s->mount->a5a4);
    } else {
        fn_80140B64(s->mount->cur, s->mount->a130);
        fn_80140BC0(s->mount->cur, s->mount->a568);
    }
    if (s->mount->Plain()) {
        s->m31c = 0;
        if (s->mount->m28c0) {
            if (s->m2ec + s->mount->m5d0 >= lbl_803D525C.time) s->m2f0 = 2;
        } else if (s->m2f0 >= 0) {
            s->m2f0--;
            if (s->m2f0 < 0) fn_8012BB9C(s, 0);
        }
    }
    if (lbl_80404F64->level->id == 0x29) {
        if (s->mount->helper.Flag() && lbl_8040641C != -1.0f) fn_801307F8(s->mount);
    }
}
