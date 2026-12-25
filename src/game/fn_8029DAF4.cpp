#include "port/types.h"
extern "C" void* memcpy(void*, const void*, ...);
struct Keys {
    S32 v[4];
    S32 count;
};
struct Rec {
    GP(Rec) next;
    S32 x4;
    Keys keys;
    char pad1c[0x90 - 0x1c];
    U32 id;
    S32 x94;
};
extern "C" {
extern GP(Rec) lbl_803D6D1C[];
void ShadowMgr__ReleaseLightSlot(Rec* s, int i);
}
extern "C" void fn_8029DAF4(unsigned id, int key)
{
    Rec* s = &lbl_803D6D1C[0][id >> 16];
    if (s->id != id) return;
    int i;
    for (i = 0; i < s->keys.count; i++)
        if (s->keys.v[i] == key) break;
    if (i == s->keys.count) return;
    ShadowMgr__ReleaseLightSlot(s, i);
    if (i < s->keys.count - 1) {
        int j = i + 1;
        memcpy(&s->keys.v[i], &s->keys.v[i + 1], (s->keys.count - j) * 4);
    }
    s->keys.count--;
}
