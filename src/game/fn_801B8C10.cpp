#include "port/types.h"
extern "C" {
extern S32 lbl_80405624;
void fn_801BCD70(int); void fn_801BCE44(int);
int fn_801B7C98(int, int, int, int); int fn_801B7F1C(int); int fn_801B7F34(int);
void* fn_801BA0CC(int, int); int fn_801B7CB8(void*, int, int); void fn_801BAC74(void*);
}
// Load a whole file: returns a malloc'd buffer (size in *outSize, error code in *outErr) or 0.
extern "C" void* fn_801B8C10(int e, S32* outSize, S32* outErr) {
    void* buf;
    fn_801BCD70(0x10);
    e = fn_801B7C98(0, e, 0, 0);
    if (!e) {
        if (outSize) *outSize = e;
        goto fail;
    } else {
        int local;
        if (!outSize) outSize = &local;
        *outSize = fn_801B7F1C(e);
        if (*outSize > 0) {
            buf = fn_801BA0CC(*outSize, 0x20);
            if (!buf) {
                fn_801B7F34(e);
                goto unlock;
            }
            if (fn_801B7CB8(buf, *outSize, e) == *outSize) goto ok;
            fn_801BAC74(buf);
        }
        fn_801B7F34(e);
    }
fail:
    if (outErr) *outErr = lbl_80405624;
unlock:
    fn_801BCE44(0x10);
    return 0;
ok:
    fn_801B7F34(e);
    fn_801BCE44(0x10);
    return buf;
}
