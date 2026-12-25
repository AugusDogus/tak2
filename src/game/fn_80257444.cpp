#include "port/types.h"
struct Row { S32 name; S32 builtin; S32 on; S32 fixed; };
struct TableBase { S32 count; virtual char* Get(int i); };
struct NameTable : TableBase { S32 active; GP(Row) rows; };
extern "C" {
int CSurfaceTable_FindType(NameTable*, char*, int);
char* strncpy(char*, char*, int);
}
// Index of the active entry named in buf; else idx, or the first active entry, with its name copied to buf.
extern "C" int fn_80257444(NameTable* o, char* buf, int idx, int len)
{
    int r = CSurfaceTable_FindType(o, buf, len - 1);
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
        strncpy(buf, name, len - 1);
        buf[len - 1] = 0;
    }
    return idx;
}
