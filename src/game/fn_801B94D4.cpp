#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=1,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=80,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=0,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=16,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=2,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=16,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=0,0x92000004=7 PPC_RET=DVDReadAsyncPrio=0,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_ARGS=a1=0x92800000,a2=64,a3=0x92000000 PPC_POKE=0x92000014=0,0x92000000=2,0x92000004=7 PPC_RET=DVDReadAsyncPrio=1,DVDGetCommandBlockStatus=5,fn_801B97B0=9
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
extern "C" {
extern S32 lbl_80405624; extern char lbl_803D48C0[];
int DVDReadAsyncPrio(void*, void*, int, int, void*, int);
int DVDGetCommandBlockStatus(void*); int fn_801B97B0(int, int); int fn_801B99AC(S32*, int, int, int, int);
void fn_801B964C(int, void*);
}
extern "C" int fn_801B94D4(void* buf, int off, S32* s) {
    if (s[5]) { lbl_80405624 = 0xc; s[7] = 0xc; return 0; }
    int aligned = off & ~31;
    lbl_80405624 = 0;
    int rem = off - aligned;
    s[5] = 1;
    s[6] = 2;
    s[7] = 0;
    s[0x1a] = rem;
    s[3] = (int)buf;
    s[4] = off;
    s[0x19] = aligned;
    int st;
    S32* cb;
    if (aligned == 0) {
        s[0x1a] = aligned;
        cb = &s[10];
        if (DVDReadAsyncPrio(cb, lbl_803D48C0, 0x20, s[1], (void*)fn_801B964C, 2) == 0) {
            s[5] = aligned;
            s[6] = aligned;
            goto err;
        }
    } else {
        cb = &s[10];
        int rc = DVDReadAsyncPrio(cb, buf, aligned, s[1], (void*)fn_801B964C, 2);
        if (rc == 0) {
            s[5] = rc;
            s[6] = rc;
            goto err;
        }
    }
    goto done;
err:
    st = fn_801B97B0(DVDGetCommandBlockStatus(cb), 3);
    lbl_80405624 = st;
    s[7] = st;
done:
    if (s[0] & 2) return 1;
    return fn_801B99AC(s, -1, 0, 0, 0);
}
