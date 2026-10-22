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
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void* fn_80086358(void*, int);
void fn_8009B6D0(char*, char*);
void fn_80115440(char*, int, int);
void fn_80117C2C(char*, int);
void fn_8011E308(void*, int);
void fn_8011E364(F32* out, char* src);   // out a1=3
void fn_8023AF58(void*, float);
}
struct Obj { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void Moved(); VS2(d) virtual void Released(); };
// Ends the active item/weapon mode of the player's item state (w; mode w+0x1b0, player w+0x21c). Modes 5, 6 and 0x1c
// end their move (fn_80115440 with 3 / 0x24 / 0x54). The carrying modes 8 and 0xd let go of the carried object
// (player+0x64d8): removed at once when `quick`, otherwise put down at the hand position plus (-0.2, 0, 0.1) in
// the player's frame and released; they and modes 4 and 0x15 then reset the hand state (player+0x5bfc). Finally
// the mode is cleared and, with no queued mode (w+0x1b8), the default one is selected.
extern "C" void fn_8011BDD8(char* w, int quick)
{
    switch (F(S32, w, 0x1b0)) {
    case 5:
        fn_80115440(F(GP(char), w, 0x21c), 3, 0);
        break;
    case 6:
        fn_80115440(F(GP(char), w, 0x21c), 0x24, 0);
        break;
    case 0x1c:
        fn_80115440(F(GP(char), w, 0x21c), 0x54, 0);
        break;
    case 8:
    case 0xd: {
        char* pl = F(GP(char), w, 0x21c);
        char* held = F(GP(char), pl, 0x64d8);
        if (held != 0) {
            if (quick != 0) {
                fn_8023AF58(held, 0.0f);
            } else {
                volatile float oy0 = 0.0f;
                PORT_TEMP0(F32, base[3]);
                fn_8011E364(base, pl + 0x5bfc);
                const F32* M = &F(F32, F(GP(char), w, 0x21c), 0x40);
                float ox = -0.20000000298023224f, oz = 0.10000000149011612f, oy = oy0;
                float tx = oz * M[6] + (ox * M[0] + oy * M[3]);
                float tz = oz * M[8] + (ox * M[2] + oy * M[5]);
                float ty = oz * M[7] + (ox * M[1] + oy * M[4]);
                float x = base[0] + tx, y = base[1] + ty, z = base[2] + tz;
                F(F32, held, 0x34) = x;
                F(F32, held, 0x3c) = z;
                F(F32, held, 0x38) = y;
                F(GP(Obj), F(GP(char), w, 0x21c), 0x64d8)->Moved();
                F(GP(Obj), F(GP(char), w, 0x21c), 0x64d8)->Released();
                char* q = F(GP(char), w, 0x21c);
                fn_8009B6D0(F(GP(char), q, 0x64d8), q);
            }
            F(S32, F(GP(char), w, 0x21c), 0x64d8) = 0;
        }
    }
    // fall through
    case 4:
    case 0x15: {
        fn_8011E308(F(GP(char), w, 0x21c) + 0x5bfc, 0);
        char* pl = F(GP(char), w, 0x21c);
        fn_80086358(pl + 0x5c4c, 0x6a);
        F(S32, pl + 0x5bfc, 0x3a4) = 1;
        break;
    }
    default:
        break;
    }
    int queued = F(S32, w, 0x1b8);
    F(S32, w, 4) = 0;
    F(S32, w, 0x1b0) = 0;
    if (queued == 0)
        fn_80117C2C(F(GP(char), w, 0x21c), 0x3e8001a);
}
