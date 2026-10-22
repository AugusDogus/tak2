// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_80406014;
void fn_802704B8(void* p);
int fn_80271F2C(int a, int b);
}
// Walks the tree like fn_8028201C, with the per-kind action fn_802704B8.
extern "C" void fn_802820B8(char* o)
{
    unsigned f = PORT_F(U32, o, 0x14);
    if (!(f & 0x40000000)) {
        lbl_80406014 = 1;
        switch (f & 3) {
        case 0: fn_802704B8(PORT_F(char*, o, 0) + 0x60); break;
        case 1:
            lbl_80406014 = fn_80271F2C(PORT_F(S32, o, 0), (f >> 29) & 1);
            if (!lbl_80406014) return;
            fn_802704B8(PORT_F(char*, o, 0));
            break;
        default: break;
        }
        if (lbl_80406014) {
            char* n = PORT_F(char*, o, 4);
            if (n) do {
                fn_802820B8(n);
                n = PORT_F(char*, n, 8);
            } while (n);
        }
    }
}
