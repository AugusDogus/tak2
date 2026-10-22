#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
extern char lbl_8034BB90[];             // ""
Entry* fn_80055060(Store*, const char*, const char*, int, int, int);   // find
Entry* fn_80055084(Store*, const char*, const char*, int, int, int, int);
Entry* fn_80054E00(Store*, const char*, const char*, int, int);
void fn_800551B0(Store*, Entry*);
int fn_80054E80(Store*, const char*, const char*, int);
void fn_80054EBC(Store*, const char*, const char*, int, int);
int fn_80054F4C(Store*, const char*, const char*, int, int);
}

// Add n to an entry's counter (creating it); returns the new value.
extern "C" int fn_80054F4C(Store* s, const char* name, const char* key, int value, int n) {
    Entry* e = fn_80055060(s, name, key, value, 0, 7);
    if (!e) e = fn_80054E00(s, name, key, value, n);
    else e->flag += n;
    fn_800551B0(s, e);
    return e->flag;
}
