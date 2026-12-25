#include "port/types.h"
#include "game/vtab.h"
struct M { S32 w[16]; };
struct E { S32 a; GP(M) m; char b[0x10]; };
extern "C" {
extern S32 lbl_804058D8;
extern E lbl_803DAF58[];
void MatrixStack__Upload(void);
}
extern "C" void MatrixStack__Load(M* src)
{
    M* d = lbl_803DAF58[lbl_804058D8].m;
    *d = *src;
    MatrixStack__Upload();
}
