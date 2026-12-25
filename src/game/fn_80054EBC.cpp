#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
int strncpy(char*, const char*, int);   // strncpy
Entry* fn_80055060(Store*, const char*, const char*, int, int, int);   // find
Entry* fn_80054E00(Store*, const char*, const char*, int, int);
void fn_800551B0(Store*, Entry*);
}

// Set an entry's flag, adding the entry if needed; notifies on change.
extern "C" void PersistentData__SetValue(Store* s, const char* name, const char* key, int value, int flag) {
    Entry* e = fn_80055060(s, name, key, value, 0, 7);
    if (!e) {
        e = fn_80054E00(s, name, key, value, flag);
        if (e) fn_800551B0(s, e);
    } else if (e->flag != flag) {
        e->flag = flag;
        fn_800551B0(s, e);
    }
}
