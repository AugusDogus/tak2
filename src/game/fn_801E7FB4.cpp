#include "port/types.h"
extern "C" {
extern S32 lbl_8040706C, lbl_80407070, lbl_80405BD4;
}
// Computes the flag word at +0x128 with the mask bits set or cleared depending on the state fields.
extern "C" int fn_801E7FB4(char* o, char* p)
{
    int a = lbl_8040706C;
    int f = PORT_F(S32, o, 0x128);
    if (f & a) return f;
    if (!PORT_F(S32, o, 0x4fc)) return f | lbl_80407070;
    int t = 1;
    if (!(PORT_F(S32, p, 0x10) & lbl_80405BD4)) t = 0;
    if (t) {
        if (!PORT_F(S32, o, 0x510)) return f | lbl_80407070;
        return (f & ~lbl_80407070) | a;
    }
    if (PORT_F(S32, o, 0x4b0)) return f | lbl_80407070;
    return f;
}
