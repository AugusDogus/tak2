#include "port/types.h"
struct File { S32 flags, f4, size; GP(void) buf; S32 off, busy, f18, err; char pad20[8]; char info[0x2c]; GP(File) self; S32 f58, len, f60, pos, rem, f6c; };
extern "C" {
extern S32 gFileError; extern char lbl_803D48C0[];
int DVDReadAsyncPrio(void*, void*, int, int, void*, int);
int DVDGetCommandBlockStatus(void*); int DVD__MapStatusToFileError(int, int); int DvdFile__WaitForCompletion(File*, int, int, int, int);
void fn_801B964C(int, void*);
}
extern "C" int fn_801B94D4(void* buf, int off, File* s) {
    if (s->busy) { gFileError = 0xc; s->err = 0xc; return 0; }
    gFileError = 0;
    s->busy = 1;
    s->f18 = 2;
    s->err = 0;
    int aligned = off & ~31;
    s->buf = buf;
    s->off = off;
    s->rem = off - aligned;
    s->pos = aligned;
    if (s->pos == 0) {
        s->rem = 0;
        if (!DVDReadAsyncPrio(s->info, lbl_803D48C0, 0x20, s->f4, (void*)fn_801B964C, 2)) {
            s->f18 = 0;
            s->busy = 0;
            gFileError = DVD__MapStatusToFileError(DVDGetCommandBlockStatus(s->info), 3);
            s->err = gFileError;
        }
    } else {
        if (!DVDReadAsyncPrio(s->info, buf, aligned, s->f4, (void*)fn_801B964C, 2)) {
            s->f18 = 0;
            s->busy = 0;
            gFileError = DVD__MapStatusToFileError(DVDGetCommandBlockStatus(s->info), 3);
            s->err = gFileError;
        }
    }
    if (s->flags & 2) return 1;
    return DvdFile__WaitForCompletion(s, -1, 0, 0, 0);
}
