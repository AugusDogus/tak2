// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1 PPC_RET=fn_802ABEEC=0x101 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0,0x92200004=0,0x92200008=0 PPC_RET=fn_802ABEEC=0x700 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0x40000000 PPC_RET=fn_802ABEEC=0x700 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=1,0x92200000=0x40000000 PPC_RET=fn_802ABEEC=0x300 PPC_VRET=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x300
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x700
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x103
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x106
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x100
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=0x920000f0=0x92100000,0x92102824=0 PPC_RET=fn_802ABEEC=0x800
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Clock { char pad[0x1c]; F32 dt; F32 time; };
struct TypeId { S32 value, mask; };
struct Actor { S32 type; char pad4[0x1f8]; S32 state; };
struct Model { char pad[0xc]; GP(void) nodes; char pad10[0xf4]; U32 flags; };
struct Inv;
struct Mover { char pad[0x18]; VS2(a) virtual Vec3f* Velocity(); };
struct Player {
    char pad[0x64]; Vec3f vel; char pad70[0x10]; GP(Model) model; char pad84[0x12c]; Mover mover;
};
struct Mount { char pad[0x2824]; S32 on; int On() { return on; } };
struct Ability { GP(Player) pl; char pad4[0xec]; GP(Mount) mount; char padf4[0x234]; F32 next; };
extern "C" {
extern Vec3f lbl_803D613C;               // zero vector
void fn_801150F4(Player*, const char*, int, int);   // set an animation input
int fn_801187FC(Player*, int, int, int, int, int);  // start a move
int fn_802ABEEC(Model*, int);            // current animation id
}
static inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
static inline float Fabs(float x) { return __builtin_fabsf(x); }
// Crouch input of a player ability block (s; owner at +0, state block +0xf0). On a surface (+0x2824): move
// 0x3000 when the owner stands still (its mover's velocity, squared, under 0.001) or plays animation 0x101, and
// from animation 0x700 after zeroing the owner's velocity (+0x64). Off a surface: move 0x3100 from animations
// 0x101..0x105, 0x300 and 0x700. The prompt lbl_80360ED8 is set in any case.
extern "C" void fn_8012E19C(Ability* s)
{
    int a = (S16)fn_802ABEEC(s->pl->model, 0);
    if (s->mount->On() && Fabs(LenSq(*(&s->pl->mover)->Velocity())) < 0.001f) {
        fn_801187FC(s->pl, 0x3000, 0, 1, 0, 1);
    } else if (s->mount->On()) {
        switch (a) {
        case 0x101:
            fn_801187FC(s->pl, 0x3000, 0, 1, 0, 1);
            break;
        case 0x700:
            s->pl->vel = lbl_803D613C;
            fn_801187FC(s->pl, 0x3000, 0, 1, 0, 1);
            break;
        }
    } else {
        switch (a) {
        case 0x101:
        case 0x102:
        case 0x103:
        case 0x104:
        case 0x105:
        case 0x300:
        case 0x700:
            fn_801187FC(s->pl, 0x3100, 0, 1, 0, 1);
            break;
        }
    }
    fn_801150F4(s->pl, "blowgunSwingRequest", 1, 0);
}
