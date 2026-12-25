#include "port/types.h"
struct Mtx44 { F32 m[4][4]; };
struct MStack { S32 x0; GP(Mtx44) top; S32 x8; GP(S32) aux; S32 x10; S32 depth; };   // 0x18
extern "C" {
extern MStack lbl_803DAF58[];
extern S32 lbl_804058D8;                 // current stack
extern S32 lbl_804060B8;
}
// Push the current matrix stack (duplicate the top).
extern "C" void MatrixStack__Push(void)
{
    Mtx44* t = lbl_803DAF58[lbl_804058D8].top;
    t[1] = t[0];
    int c = lbl_804058D8;
    if (!c) {
        S32* a = lbl_803DAF58[c].aux;
        lbl_803DAF58[c].aux = a + 1;
        a[1] = lbl_804060B8;
    }
    lbl_803DAF58[lbl_804058D8].top++;
    lbl_803DAF58[lbl_804058D8].depth++;
}
