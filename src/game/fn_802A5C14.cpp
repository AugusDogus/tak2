#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" int fn_80190E70(const char* s);
struct T { char pad[0x14]; U32 n14; };

struct Ob { char pad[5]; unsigned char b5; char pad2[0x16]; GP(T) p1c; char pad3[8]; GP(F32) p28; GP(unsigned char) p2c; char pad4[0xc]; S32 c3c; S32 c40; };
struct O { char pad[0xf0]; GP(Ob) e[4]; };
static inline U32 AddString(U32 n, const char* s)
{
    n++;
    n += fn_80190E70(s);
    return n;
}
extern "C" int fn_802A5C14(O* o, int k) {
    Ob* e = o->e[k];
    unsigned n = 0;
    if (!e || !e->b5) return 0;
    int t = e->c3c + 0x34;
    if (e->p28) {
        for (unsigned i = 0; i < e->p1c->n14; i++) {
            if (e->p2c[i] == 5) n = AddString(n, *(GP(char)*)&e->p28[i]);
        }
    }
    t += n;
    e->c40 = n;
    return t + (((t ^ 0xf) + 1) & 0xf);
}
