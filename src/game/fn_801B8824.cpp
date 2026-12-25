#include "game/sysglob.h"
extern "C" { void fn_801BCA60(); void fn_801BC6C0(); void Task__ShutdownPool(); void FileStream__ShutdownPools(); void free(int); }
extern "C" void App__ShutdownRuntime() {
    gHeapInfo.magic = 0x12345678;
    fn_801BCA60();
    fn_801BC6C0();
    Task__ShutdownPool();
    FileStream__ShutdownPools();
    if (gHeapInfo.base) { free(gHeapInfo.base); gHeapInfo.base = 0; }
    gHeapInfo.heap = 0;
}
