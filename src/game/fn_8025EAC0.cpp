// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a2=0
// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
typedef struct SB { S32 pad0; S32 mode; S32 count; U32 used; GP(S32) entries; } SB;
int fn_8020CAE0(int);
}
extern "C" int fn_8025EAC0(void *unused, SB *sb) {
    int ret = 0;
    int avail[32];
    int n, i, idx;
    switch (sb->mode) {
    case 1:
        ret = sb->entries[fn_8020CAE0(sb->count)];
        break;
    case 2:
        n = 0;
        for (i = 0; i < sb->count; i++) {
            if (!(sb->used & (1 << i))) {
                avail[n] = i;
                n++;
            }
        }
        if (n == 0) {
            sb->used = n;
            idx = fn_8020CAE0(sb->count);
        } else {
            idx = avail[fn_8020CAE0(n)];
        }
        sb->used = sb->used | (1 << idx);
        ret = sb->entries[idx];
        break;
    case 3:
        if (fn_8020CAE0(100) <= 19) {
            idx = fn_8020CAE0(sb->count);
        } else {
            idx = (sb->used + 1) % (unsigned)sb->count;
        }
        sb->used = idx;
        ret = sb->entries[idx];
        break;
    }
    return ret;
}
