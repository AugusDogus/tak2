#include "port/types.h"
extern "C" {
S32* FileHandle__Open(int, S32*, int);
void DebugPrintf(const char*, ...); void fn_801B7718(int, int);
int OSDisableInterrupts(); int OSDisableScheduler(); int OSEnableScheduler(); void OSRestoreInterrupts(int);
int fn_801B8FD4(S32*); void fn_801B9E58(int); void* MemAlloc(int, int);
int FileHandle__Read(S32*, void*, int, int); int FileHandle__Close(S32*, int);
}
extern "C" S32* UberFile_OpenAsync(int name, GP(void)* outBuf, S32* outSize) {
    int i;
    S32* e = FileHandle__Open(name, 0, 2);
    if (!e) {
        DebugPrintf("Can't open uber file %s for async load (will load raw file instead).", name);
        fn_801B7718(name, 1);
        goto zero;
    }
    i = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(i);
    *outSize = fn_801B8FD4(e);
    fn_801B9E58(1);
    *outBuf = MemAlloc(*outSize, 0x20);
    fn_801B9E58(0);
    i = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(i);
    if (*outBuf) {
        FileHandle__Read(e, *outBuf, *outSize, 0);
        return e;
    }
    FileHandle__Close(e, 0);
zero:
    return 0;
}
