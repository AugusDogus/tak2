#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
int fn_80191044(char*, const char*, int);   // strncpy
Entry* fn_80055060(Store*, const char*, const char*, int, int, int);   // find
Entry* fn_80054E00(Store*, const char*, const char*, int, int);
void fn_800551B0(Store*, Entry*);
}

// Append an entry (0x140 at most).
extern "C" Entry* fn_80054E00(Store* s, const char* name, const char* key, int value, int flag) {
    if (s->count > 0x13f) return 0;
    Entry* e = &s->e[s->count++];
    fn_80191044(e->name, name, 0x18);
    fn_80191044(e->key, key, 0x20);
    e->value = value;
    e->flag = flag;
    return e;
}
