#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
extern "C" int fn_80190E70(const char* s);
struct T { char pad[0x14]; U32 n14; };
struct Ob { char pad[5]; unsigned char b5; char pad2[0x16]; GP(T) p1c; char pad3[8]; GP(GP(char)) p28; GP(unsigned char) p2c; char pad4[0xc]; S32 c3c; S32 c40; };
extern "C" int fn_802A5C14(char* o, int k) {
    GP(Ob)* tb = (GP(Ob)*)(o + 0xf0);
    Ob* e = *(GP(Ob)*)((char*)(int)tb + (k << 2));
    unsigned n = 0;
    if (!e || !e->b5) return 0;
    int base = e->c3c + 0x34;
    if (e->p28) {
        unsigned i = 0;
        int off = 0;
        if (n < e->p1c->n14) {
            do {
                if (e->p2c[i] == 5) {
                    n++;
                    n += fn_80190E70(*(GP(char)*)((char*)e->p28 + off));
                }
                i++;
                off += 4;
            } while (i < e->p1c->n14);
        }
    }
    int t = base + n;
    e->c40 = n;
    return t + (((t ^ 0xf) + 1) & 0xf);
}
