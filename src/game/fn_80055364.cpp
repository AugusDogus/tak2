#include "port/types.h"
struct Entry { char name[0x18]; char key[0x20]; S32 value; S32 flag; };
struct Store { S32 a, b; S32 count; Entry e[0x140]; };

// Save size of the store, rounded up to 16 bytes.
extern "C" int fn_80055364(Store* s) {
    int n = s->count * 64 + 4;
    return n + (((n ^ 0xf) + 1) & 0xf);
}
