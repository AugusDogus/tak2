#ifndef GAME_SYSGLOB_H
#define GAME_SYSGLOB_H
#include "port/types.h"
// System/arena manager globals at gHeapInfo (App__InitializeRuntime..fn_801B88C8).
struct SysGlob {
    S32 size;       // arena size
    S32 f4;
    S32 base;       // arena base
    S32 heap;       // main heap handle
    S32 heapOk;
    S32 f14;
    S32 heap2;      // second heap handle
    S32 f1c;
    U8 f20[4];
    S32 f24, f28, f2c, f30, f34;
    S32 magic;      // 0x87654321 initialised, 0x12345678 shut down
};
#ifndef TAK2_HOST
extern "C" SysGlob gHeapInfo;
#else
#define gHeapInfo (*(SysGlob*)GM(0x803A6924))
#endif
#endif
