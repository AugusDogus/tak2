#include "port/types.h"
extern "C" {
extern char lbl_8038010C[];
extern S32 lbl_80405FDC, lbl_80405FD4, lbl_80405FE0;
extern F32 lbl_80405FD0;
extern S16 lbl_80405FD8;
void fn_80238B2C(void);
void fn_80238B50(void);
void RADSetMemory(void (*a)(void), void (*b)(void));
void BinkOpenNGCSound(void);
int BinkSetSoundSystem(void (*f)(void), void* p);
void fn_8023960C(void);
void GXFlush(void);
void GXDisableBreakPt(void);
void GXDrawDone(void);
}
struct Pair { S32 a, b; };
// Initialises the stream state: registers the two callbacks and starts the worker with a copy of the default record.
extern "C" int fn_80238C88(void* unused, int a, float f)
{
    Pair p = *(Pair*)lbl_8038010C;
    RADSetMemory(fn_80238B2C, fn_80238B50);
    lbl_80405FD0 = f; int z = 0;
    lbl_80405FDC = -1;
    
    lbl_80405FD4 = z;
    BinkSetSoundSystem(BinkOpenNGCSound, &p);
    lbl_80405FD8 = z;
    fn_8023960C();
    lbl_80405FE0 = a;
    GXFlush();
    GXDisableBreakPt();
    GXDrawDone();
    return 1;
}
