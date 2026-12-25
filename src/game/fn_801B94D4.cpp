// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=1,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=0,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=16,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=2,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=16,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=0,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=64,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=2,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
struct File { S32 flags, f4, size; GP(void) buf; S32 off, busy, f18, err; char pad20[8]; char info[0x2c]; GP(File) self; S32 f58, len, f60, pos, rem, f6c; };
extern "C" {
extern S32 lbl_80405624; extern char lbl_803D48C0[];
int DVDReadAsyncPrio(void*, void*, int, int, void*, int);
int DVDGetCommandBlockStatus(void*); int fn_801B97B0(int, int); int fn_801B99AC(File*, int, int, int, int);
void fn_801B964C(int, void*);
}
extern "C" int fn_801B94D4(void* buf, int off, File* s) {
    if (s->busy) { lbl_80405624 = 0xc; s->err = 0xc; return 0; }
    lbl_80405624 = 0;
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
            lbl_80405624 = fn_801B97B0(DVDGetCommandBlockStatus(s->info), 3);
            s->err = lbl_80405624;
        }
    } else {
        if (!DVDReadAsyncPrio(s->info, buf, aligned, s->f4, (void*)fn_801B964C, 2)) {
            s->f18 = 0;
            s->busy = 0;
            lbl_80405624 = fn_801B97B0(DVDGetCommandBlockStatus(s->info), 3);
            s->err = lbl_80405624;
        }
    }
    if (s->flags & 2) return 1;
    return fn_801B99AC(s, -1, 0, 0, 0);
}
