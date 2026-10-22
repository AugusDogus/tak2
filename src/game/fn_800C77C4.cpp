// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=0x10,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=1,a1+0x92c=0x10,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=0,a1+0x92c=0x10,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=1,0x92110000=0
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=0,a1+0x92c=1,0x92110000=0 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=1,a1+0x92c=1,0x92110000=1
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=1,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=0,a1+0x934=2,a1+0x92c=0x10,0x92110000=1 PPC_FEWVALS=3
// ppcdiff-run: PPC_POKE=a1+0x908=0x92100000,0x92100080=0x92110000,0x803D527C=0x41200000,0x80404F64=0x92000000,a1+0x960=1,a1+0x934=2,a1+0x92c=0x10,0x92110000=1
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D527C;                 // game time
extern char* lbl_80404F64;               // game globals
extern char lbl_8035BBF4[];              // burst sound name
extern char lbl_80354894[];              // "NMOctoDie"
void fn_800B6808(char*, int);            // set action
void fn_800D0928(char*);
void fn_8010F108(char*, int);
float fn_8018CF54(float);                // sqrt
void fn_801C0BFC(char*, Vec3f*, int);    // sound at position
void fn_8023AF58(void*, float);
int fn_8023B8C8(char*, int, int, int, int);   // play animation
int fn_8028D774(const char*, Vec3f*, int, int, int, int, float, float, float, float, int, int, int, int);
}
struct Obj { char pad[0x30]; VS8(a) VS3(b) virtual void S11(int); };
static inline float Mulf(float a, float b)
{
    volatile float r = a * b;
    return r;
}
// Enemy death launch (sibling of fn_800C7A70 / fn_800C7D7C): thrown away from the point p+0x90c with unit horizontal
// speed and 6 up, animation 0x900; an enemy dying in state 0x10 while holding the player (p+0x908, model flag 1)
// releases them. In the next phase it bursts (sound, "NMOctoDie" effect) and is removed.
extern "C" void fn_800C77C4(char* p)
{
    if (F(S32, p, 0x960) != 0)
        return;
    switch (F(S32, p, 0x934)) {
    case 0: {
        F(F32, p, 0x890) = lbl_803D527C + 3.0f;
        float dx = F(F32, p, 0x34) - F(F32, p, 0x90c), dz = F(F32, p, 0x3c) - F(F32, p, 0x914), dy = F(F32, p, 0x38) - F(F32, p, 0x910);
        float inv = 1.0f / fn_8018CF54(Mulf(dx, dx) + Mulf(dy, dy) + Mulf(dz, dz));
        F(F32, p, 0x64) = Mulf(dx, inv);
        F(F32, p, 0x6c) = Mulf(dz, inv);
        F(F32, p, 0x68) = 6.0f;
        fn_8023B8C8(p, 0x900, 1, 0, 0);
        fn_800B6808(p, 1);
        if (F(S32, p, 0x92c) == 0x10) {
            char* held = F(GP(char), p, 0x908);
            if (F(U16, F(GP(char), held, 0x80), 2) & 1) {
                F(S32, lbl_80404F64, 0x38dc) = 0;
                fn_8010F108(held, 1);
                ((Obj*)held)->S11(0);
            }
        }
        F(S32, p, 0x960) = 1;
        F(F32, p, 0x964) = lbl_803D527C;
        break;
    }
    case 1:
        fn_8023AF58(p, 0.0f);
        fn_800D0928(p);
        fn_801C0BFC(lbl_8035BBF4, (Vec3f*)(p + 0x34), 0);
        fn_8028D774(lbl_80354894, (Vec3f*)(p + 0x34), 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0, 0);
        break;
    default:
        break;
    }
}
