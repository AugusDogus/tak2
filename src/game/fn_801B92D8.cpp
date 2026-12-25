// ppcdiff-run: PPC_ARGS=a2=0
#include "port/types.h"
struct File { S32 flags, f4, size; GP(void) buf; S32 off, busy, f18, err; char pad20[8]; char info[0x2c]; GP(File) self; S32 f58, len; char pad60[0xc]; S32 f6c; };
extern "C" {
extern S32 lbl_80405624;
File* fn_801B9AC8(); int DVDConvertPathToEntrynum(const char*); int fn_8019E38C(int, void*);
void fn_801B8EDC(const char*); void fn_801B9B48(void*);
}
extern "C" int fn_801B92D8(const char* path, GP(File)* out, int flags) {
    lbl_80405624 = 0;
    *out = 0;
    File* e = fn_801B9AC8();
    if (out) {
        e->f4 = 0;
        e->busy = 0;
        e->f18 = 0;
        e->flags = flags;
        e->f6c = -1;
        int n = DVDConvertPathToEntrynum(path);
        int ok;
        if (n != -1 && fn_8019E38C(n, e->info)) ok = 1;
        else ok = 0;
        if (ok) {
            e->self = e;
            e->size = e->len;
            *out = e;
            fn_801B8EDC(path);
            return 1;
        }
        fn_801B9B48(e);
    }
    lbl_80405624 = 1;
    return 0;
}
