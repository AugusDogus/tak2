#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
struct Sub { char pad[0xb0]; char b0[1]; };
struct Nd2 { char pad[0xc4]; GP(Nd2) next; char pad2[0xd4 - 0xc8]; GP(struct Rs) r; GP(Sub) sub; };
struct Rs { char pad[4]; S32 f4; };
struct Ent { U32 key; GP(Nd2) first; };
struct H { char pad[8]; S32 f8; char pad2[8]; GP(Ent) tab; };
extern "C" {
char* fn_802B0370(char*, int);
Rs* fn_802AC470(unsigned, char*);
void fn_802AC7BC(Nd2*, int);
}
extern "C" void fn_802B0424(unsigned self, H* h, int idx, unsigned flags)
{
    Ent* e = &h->tab[idx];
    int bit = (flags & 0x10) != 0;
    unsigned key = self;
    if (bit)
        key = self | 1;
    if (e->key != key) {
        Nd2* n = e->first;
        int off = idx << 3;
        while (n) {
            char* a;
            if (bit)
                a = fn_802B0370((char*)n->sub + 0xb0, h->f8);
            else
                a = (char*)n->sub + 0xb0;
            n->r = fn_802AC470(self, a);
            if (n->r)
                fn_802AC7BC(n, n->r->f4 + 0x14);
            n = n->next;
        }
        unsigned k2 = self;
        if (flags & 0x10)
            k2 = k2 | 1;
        *(U32*)((char*)h->tab + off) = k2;
    }
}
