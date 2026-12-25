#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=5,a2=8 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=7 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=9 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=5,a2=10 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_ARGS=a1=6,a2=8 PPC_POKE=0x803D6D1C=0x81000000,0x81000090=5,0x81000018=3,0x81000008=7,0x8100000c=8,0x81000010=9
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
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
void fn_8029E934(Rec* s, int i);
}
extern "C" void fn_8029DAF4(unsigned id, int key)
{
    Rec* s = &lbl_803D6D1C[0][id >> 16];
    if (s->id != id) return;
    int i;
    for (i = 0; i < s->keys.count; i++)
        if (s->keys.v[i] == key) break;
    if (i == s->keys.count) return;
    fn_8029E934(s, i);
    if (i < s->keys.count - 1) {
        int j = i + 1;
        memcpy(&s->keys.v[i], &s->keys.v[i + 1], (s->keys.count - j) * 4);
    }
    s->keys.count--;
}
