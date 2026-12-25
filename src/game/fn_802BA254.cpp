#include "port/types.h"
struct Ent { S32 a, b, c, d, e, f; };
extern "C" {
extern S32 lbl_804058D8;
extern S32 lbl_804060B8;
extern Ent lbl_803DAF58[];
void MatrixStack__Upload(void);
}
extern "C" void MatrixStack__Pop(void)
{
    int i = lbl_804058D8;
    lbl_803DAF58[i].f--;
    lbl_803DAF58[i].b -= 0x40;
    if (i == 0) {
        char* b = (char*)&lbl_803DAF58[0].d;
        S32* p = *(GP(S32)*)(b + i);
        *(GP(S32)*)(b + i) = p - 1;
        lbl_804060B8 = p[-1];
    }
    MatrixStack__Upload();
}
