#include "game/sysglob.h"
extern "C" {
extern int gEngine;
int MemInit(); void Debug__InitializeMessageBuffer(unsigned char, int); void fn_801B8620(int);
int fn_801AC524(int); int FileStream__InitializePools(int, int, int); void fn_801B8A90(int);
int Task__InitializePool(int); void fn_801BC648(); void Profiler_Init(int);
}
extern "C" int App__InitializeRuntime() {
    if (gHeapInfo.magic == (int)0x87654321) return 1;
    gHeapInfo.magic = 0x87654321;
    if (!MemInit()) return 0;
    Debug__InitializeMessageBuffer(gHeapInfo.f20[0], 1);
    fn_801B8620(gHeapInfo.f24);
    int a = gHeapInfo.f2c;
    int b = gHeapInfo.f28;
    FileStream__InitializePools(a, b, fn_801AC524(gEngine));
    fn_801B8A90(gHeapInfo.f28);
    Task__InitializePool(gHeapInfo.f30);
    fn_801BC648();
    Profiler_Init(gHeapInfo.f34);
    return 1;
}
