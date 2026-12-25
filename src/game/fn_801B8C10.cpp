#include "port/types.h"
extern "C" {
extern S32 gFileError;
void Profiler_Start(int); void Profiler_Stop(int);
int fn_801B7C98(int, int, int, int); int fn_801B7F1C(int); int fn_801B7F34(int);
void* MemAlloc(int, int); int fn_801B7CB8(void*, int, int); int MemFree(void*);
}
// Load a whole file: returns a malloc'd buffer (size in *outSize, error code in *outErr) or 0.
extern "C" void* File__LoadToBuffer(int e, S32* outSize, S32* outErr) {
    void* buf;
    Profiler_Start(0x10);
    e = fn_801B7C98(0, e, 0, 0);
    if (!e) {
        if (outSize) *outSize = e;
        goto fail;
    } else {
        int local;
        if (!outSize) outSize = &local;
        *outSize = fn_801B7F1C(e);
        if (*outSize > 0) {
            buf = MemAlloc(*outSize, 0x20);
            if (!buf) {
                fn_801B7F34(e);
                goto unlock;
            }
            if (fn_801B7CB8(buf, *outSize, e) == *outSize) goto ok;
            MemFree(buf);
        }
        fn_801B7F34(e);
    }
fail:
    if (outErr) *outErr = gFileError;
unlock:
    Profiler_Stop(0x10);
    return 0;
ok:
    fn_801B7F34(e);
    Profiler_Stop(0x10);
    return buf;
}
