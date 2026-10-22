// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80406010;
void fn_8029BDBC(char*);
int fn_80271F2C(int a, int b);
}
// Walks the tree: nodes without the skip flag (bit 30 of +0x14) run their kind action (low 2 bits) and, when it succeeds, their children (+4, linked by +8).
extern "C" void fn_8028201C(char* o)
{
    unsigned f = PORT_F(U32, o, 0x14);
    if (!(f & 0x40000000)) {
        lbl_80406010 = 1;
        switch (f & 3) {
        case 0: fn_8029BDBC(o); break;
        case 1: lbl_80406010 = fn_80271F2C(PORT_F(S32, o, 0), (f >> 29) & 1); break;
        default: break;
        }
        if (lbl_80406010) {
            char* n = PORT_F(char*, o, 4);
            if (n) do {
                fn_8028201C(n);
                n = PORT_F(char*, n, 8);
            } while (n);
        }
    }
}
