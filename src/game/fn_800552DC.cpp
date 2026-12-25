#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
extern char lbl_8034BB90[];             // ""
int strncasecmp(const char*, const char*, int);   // strncmp
Entry* fn_80055060(Store*, const char*, const char*, int, int, int);   // find
Entry* fn_80055084(Store*, const char*, const char*, int, int, int, Entry*);
}

// Sum of the counters of all entries with this name.
extern "C" int PersistentData__TallyDataByNameImpl(Store* s, const char* name) {
    int n = 0;
    for (Entry* e = fn_80055060(s, name, lbl_8034BB90, 0, 0, 1); e; e = fn_80055084(s, name, lbl_8034BB90, 0, 0, 1, e))
        n += e->flag;
    return n;
}
