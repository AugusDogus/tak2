#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_ARGS=a1=0
// ppcdiff-run: PPC_ARGS=a1=1
#include "game/vtab.h"
struct Msk { S32 val, mask; };
extern "C" { extern Msk lbl_803C5CFC; extern S32 lbl_8040706C; }
struct Q { char d[0x30]; VS8(a) VS8(b) VS8(c) VS5(d) virtual int Test(char* o); };   // slot 29
struct Nd { char pad[0x14]; S32 a; S32 b; GP(char) pad2; GP(Nd) next; };   // +0x14, +0x18, next at +0x28
// Adds the ids of the list of q (+0x1c) that belong to the other side of the pair (+0x14/+0x18) to the small list at +0x588; skipped in state 3 or when the object accepts.
extern "C" void fn_80201914(char* o, char* p, char* q)
{
    if ((PORT_F(S32, p, 0) & lbl_803C5CFC.mask) == lbl_803C5CFC.val) {
        if (((Q*)p)->Test(o) & lbl_8040706C) return;
    } else if (PORT_F(S32, o, 0x630) == 3) return;
    PORT_F(S32, o, 0x630) = 0;
    char* l = o + 0x588;
    if (!q) return;
    if (o == PORT_F(char*, q, 0x14)) {
        char* n = PORT_F(char*, q, 0x1c);
        if (n) do {
            int c = PORT_F(S32, l, 4);
            if (c >= PORT_F(S32, l, 8)) break;
            int id = PORT_F(S32, n, 0x18);
            PORT_F(S32, PORT_F(char*, l, 0xc), c * 4) = id;
            PORT_F(S32, l, 4) = c + 1;
            n = PORT_F(char*, n, 0x28);
        } while (n);
    } else if (o == PORT_F(char*, q, 0x18)) {
        char* n = PORT_F(char*, q, 0x1c);
        if (n) do {
            int c = PORT_F(S32, l, 4);
            if (c >= PORT_F(S32, l, 8)) break;
            int id = PORT_F(S32, n, 0x14);
            PORT_F(S32, PORT_F(char*, l, 0xc), c * 4) = id;
            PORT_F(S32, l, 4) = c + 1;
            n = PORT_F(char*, n, 0x28);
        } while (n);
    }
}
