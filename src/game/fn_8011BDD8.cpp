// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=1,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=1,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=1,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=1,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=2,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=2,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=2,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=2,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=3,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=3,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=3,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=3,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=4,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=4,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=4,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=4,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=5,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=5,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=5,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=5,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=6,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=6,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=6,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=6,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=7,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=7,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=7,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=7,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=8,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=8,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=8,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=8,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0xd,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0xd,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0xd,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0xd,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x14,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x14,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x14,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x14,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x15,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x15,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x15,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x15,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x1c,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x1c,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x1c,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x1c,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x1d,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=0x1d,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x1d,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=0x1d,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=9,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=0 PPC_POKE=a1+0x1b0=9,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=0
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=9,a1+0x21c=0x92100000,0x921064d8=0,a1+0x1b8=1
// ppcdiff-run: PPC_ARGS=a2=1 PPC_POKE=a1+0x1b0=9,a1+0x21c=0x92100000,0x921064d8=0x92200000,a1+0x1b8=1
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct ObjBase { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); VS2(d) virtual void Released(); };
struct Held : ObjBase { Vec3f pos; };
struct Weapon { char pad[0x50]; char m50[0x354]; S32 mode; };
struct Player { char pad[0x40]; Mtx33 rot; char pad64[0x5b98]; Weapon weapon; char pad5fa4[0x534]; GP(Held) held; };
struct Inv {
    char pad0[4]; S32 m4; char pad8[0x1a8]; S32 m1b0, m1b4, cur; char pad1bc[0x60]; GP(Player) o;
    bool Active() { bool on = true; if (!cur) on = false; return on; }
};
extern "C" {
void fn_80086358(char*, int);
void fn_8009B6D0(Held*, Player*);
void fn_80115440(Player*, int, int);
void fn_80117C2C(Player*, int);
void fn_8011E308(Weapon*, int);
Vec3f fn_8011E364(Weapon* src);
void fn_8023AF58(Held*, float);
}
static inline void SetMode(Weapon* w, int anim, int m) { fn_80086358(w->m50, anim); w->mode = m; }
// Ends the active item/weapon mode of the player's item state (w; mode w+0x1b0, player w+0x21c). Modes 5, 6 and 0x1c
// end their move (fn_80115440 with 3 / 0x24 / 0x54). The carrying modes 8 and 0xd let go of the carried object
// (player+0x64d8): removed at once when `quick`, otherwise put down at the hand position plus (-0.2, 0, 0.1) in
// the player's frame and released; they and modes 4 and 0x15 then reset the hand state (player+0x5bfc). Finally
// the mode is cleared and, with no queued mode (w+0x1b8), the default one is selected.
extern "C" void fn_8011BDD8(Inv* w, int quick)
{
    switch ((U32)w->m1b0) {
    case 0:
    case 3:
    case 0x14:
        break;
    case 5:
        fn_80115440(w->o, 3, 0);
        break;
    case 6:
        fn_80115440(w->o, 0x24, 0);
        break;
    case 0x1c:
        fn_80115440(w->o, 0x54, 0);
        break;
    case 8:
    case 0xd:
        if (w->o->held) {
            if (quick) {
                fn_8023AF58(w->o->held, 0.0f);
            } else {
                Vec3f off(-0.2f, 0.0f, 0.1f);
                w->o->held->pos = fn_8011E364(&w->o->weapon) + off * w->o->rot;
                w->o->held->Moved();
                w->o->held->Released();
                fn_8009B6D0(w->o->held, w->o);
            }
            w->o->held = 0;
        }
    case 4:
    case 0x15:
        fn_8011E308(&w->o->weapon, 0);
        SetMode(&w->o->weapon, 0x6a, 1);
        break;
    }
    w->m1b0 = 0;
    w->m4 = 0;
    if (!w->Active()) fn_80117C2C(w->o, 0x3e8001a);
}
