#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };
extern "C" {
void* memcpy(void*, const void*, ...);
void fn_80055384(Store*);
}

// Save the store into buf (count + entries) or load it back.
extern "C" void fn_800553A4(Store* s, S32* buf, int save) {
    if (save) {
        buf[0] = s->count;
        memcpy(buf + 1, s->e, s->count * 64);
    } else {
        int n = buf[0];
        s->count = n;
        memcpy(s->e, buf + 1, n * 64);
    }
    fn_80055384(s);
}
