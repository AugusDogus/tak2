// ppcdiff-run: PPC_CMPVALS=1
#include "port/types.h"
#include "math/vec.h"
extern "C" { extern F32 lbl_8037F734[], lbl_8037F738[]; }
extern "C" void fn_8021D270(Vec4f* out, GP(char)* pp)
{
    char* p = *pp;
    if (p) {
        Vec4f t(PORT_F(F32, p, 4), PORT_F(F32, p, 0xc), PORT_F(F32, p, 0x10), PORT_F(F32, p, 0x18));
        *out = t;
    } else {
        float a = lbl_8037F734[0];
        float b = lbl_8037F738[0];
        out->y = a;
        out->w = b;
        out->x = a;
        out->z = b;
    }
}
