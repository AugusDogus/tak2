#include "port/types.h"
#include "game/vtab.h"
struct M { S32 w[16]; };
struct E { S32 a; GP(M) m; char b[0x10]; };
extern "C" {
extern S32 lbl_804058D8;
extern E lbl_803DAF58[];
void fn_802BA304(void);
}
extern "C" void fn_802B973C(M* src)
{
    M* d = lbl_803DAF58[lbl_804058D8].m;
    *d = *src;
    fn_802BA304();
}
