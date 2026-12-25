#include "port/types.h"
struct File { S32 flags, f4, size; GP(void) buf; S32 off, busy, f18, err; char pad20[8]; char info[0x2c]; GP(File) self; S32 f58, len; char pad60[0xc]; S32 f6c; };
extern "C" {
extern S32 gFileError;
File* DvdFile__Create(); int DVDConvertPathToEntrynum(const char*); int DVDFastOpen(int, void*);
void fn_801B8EDC(const char*); void DvdFile__Destroy(void*);
}
extern "C" int fn_801B92D8(const char* path, GP(File)* out, int flags) {
    gFileError = 0;
    *out = 0;
    File* e = DvdFile__Create();
    if (out) {
        e->f4 = 0;
        e->busy = 0;
        e->f18 = 0;
        e->flags = flags;
        e->f6c = -1;
        int n = DVDConvertPathToEntrynum(path);
        int ok;
        if (n != -1 && DVDFastOpen(n, e->info)) ok = 1;
        else ok = 0;
        if (ok) {
            e->self = e;
            e->size = e->len;
            *out = e;
            fn_801B8EDC(path);
            return 1;
        }
        DvdFile__Destroy(e);
    }
    gFileError = 1;
    return 0;
}
