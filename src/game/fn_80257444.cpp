#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
struct Row { S32 name; S32 builtin; S32 on; S32 fixed; };
struct TableBase { S32 count; virtual char* Get(int i); };
struct NameTable : TableBase { S32 active; GP(Row) rows; };
extern "C" {
int fn_801CE3A8(NameTable*, char*, int);
char* fn_80191044(char*, char*, int);
}
// Index of the active entry named in buf; else idx, or the first active entry, with its name copied to buf.
extern "C" int fn_80257444(NameTable* o, char* buf, int idx, int len)
{
    int r = fn_801CE3A8(o, buf, len - 1);
    if (r >= 0 && o->rows[r].on) return r;
    char* name;
    if (idx >= 0 && idx < o->count) {
        name = o->Get(idx);
        if (!name || !o->rows[idx].on) idx = -1;
    }
    if (idx < 0 || idx >= o->count) {
        for (idx = 0; idx < o->count; idx++) {
            if (o->rows[idx].on) break;
        }
        if (idx >= o->count) idx = 0;
        name = o->Get(idx);
    }
    if (!name) buf[0] = 0;
    else {
        fn_80191044(buf, name, len - 1);
        buf[len - 1] = 0;
    }
    return idx;
}
