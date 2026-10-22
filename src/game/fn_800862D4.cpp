#include "port/types.h"
struct Inv { GP(char) owner; GP(char) items[0x6a]; S32 cur; };
extern "C" {
int fn_80086538(Inv*, int);
int fn_80086580(Inv*, int);
int fn_800864C0(Inv*);
char* fn_80086A68(char*, int);
}
// Add an item of this type: stack onto an existing slot, or create it in a free slot; 1 on success.
extern "C" int fn_800862D4(Inv* v, int type)
{
    int k = fn_80086538(v, type);
    if (k != 0x6a) return fn_80086580(v, k);
    int slot = fn_800864C0(v);
    int r = 0;
    if (slot) {
        char* it = fn_80086A68(v->owner, type);
        v->items[slot] = it;
        r = 1;
        if (!it) r = 0;
    }
    return r;
}
