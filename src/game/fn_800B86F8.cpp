#include "port/types.h"
#include "game/vtab.h"
struct O { char pad[0xa0]; VS8(a) VS7(b) virtual void G(float); virtual void F(float); };
extern "C" int CActor_StartAnimation(char*, int, int, int, int);
extern "C" void fn_800B6808(char*, int);
extern "C" void CEnemy_SetState(char*, int);
extern "C" void fn_800B86F8(char* p)
{
    if (PORT_F(S32, p, 0x960) != 0) return;
    switch (PORT_F(S32, p, 0x934)) {
    case 0: {
        CActor_StartAnimation(p, 0x200, 0, 0, 0);
        char* m = p + 0x40c;
        PORT_F(F32, p, 0x4dc) = 2.5f;
        ((O*)(p + 0x40c))->F(2.5f);
        ((O*)(p + 0x40c))->G(2.5f);
        int on = 0;
        if (PORT_F(S32, m, 4) != 0) on = 1;
        PORT_F(S32, p, 0x4b0) = on;
        fn_800B6808(p, 1);
        PORT_F(S32, m, 0x84) = 0;
        PORT_F(S32, m, 0x90) = 1;
        break;
    }
    case 1:
        if (PORT_F(S32, p, 0x488) != 0) {
            PORT_F(S32, p, 0x4b0) = 0;
            CEnemy_SetState(p, 1);
        }
        break;
    case 2:
        break;
    }
}
