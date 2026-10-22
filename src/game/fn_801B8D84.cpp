#include "port/types.h"
extern "C" {
S32* fn_801B8D10(int, S32*, int);
int fn_801B77D8(const char*, ...); void fn_801B7718(int, int);
int OSDisableInterrupts(); int OSDisableScheduler(); int OSEnableScheduler(); void OSRestoreInterrupts(int);
int fn_801B8FD4(S32*); void fn_801B9E58(int); void* fn_801BA0CC(int, int);
void fn_801B9050(S32*, void*, int, int); void fn_801B91B0(S32*, int);
}
extern "C" S32* fn_801B8D84(int name, GP(void)* outBuf, S32* outSize) {
    int i;
    S32* e = fn_801B8D10(name, 0, 2);
    if (!e) {
        fn_801B77D8("Can't open uber file %s for async load (will load raw file instead).", name);
        fn_801B7718(name, 1);
        goto zero;
    }
    i = OSDisableInterrupts();
    OSDisableScheduler();
    OSRestoreInterrupts(i);
    *outSize = fn_801B8FD4(e);
    fn_801B9E58(1);
    *outBuf = fn_801BA0CC(*outSize, 0x20);
    fn_801B9E58(0);
    i = OSDisableInterrupts();
    OSEnableScheduler();
    OSRestoreInterrupts(i);
    if (*outBuf) {
        fn_801B9050(e, *outBuf, *outSize, 0);
        return e;
    }
    fn_801B91B0(e, 0);
zero:
    return 0;
}
