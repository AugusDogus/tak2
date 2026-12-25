#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
extern char lbl_8034BB90[];             // ""
int strncasecmp(const char*, const char*, int);   // strncmp
Entry* fn_80055060(Store*, const char*, const char*, int, int, int);   // find
Entry* fn_80055084(Store*, const char*, const char*, int, int, int, Entry*);
}

// Find the next entry after `after` (or the first) matching the fields selected by mask:
// 1 name, 2 key, 4 value, 8 flag.
extern "C" Entry* fn_80055084(Store* s, const char* name, const char* key, int value, int flag, int mask, Entry* after) {
    int start;
    if (!after) start = 0;
    else start = after - s->e + 1;
    for (int i = start; i < s->count; i++) {
        Entry* e = &s->e[i];
        if ((mask & 4) && e->value != value) continue;
        if ((mask & 8) && e->flag != flag) continue;
        if ((mask & 2) && strncasecmp(e->key, key, 0x20)) continue;
        if ((mask & 1) && strncasecmp(e->name, name, 0x18)) continue;
        return e;
    }
    return 0;
}
