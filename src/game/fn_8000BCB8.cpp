#include "port/types.h"
struct Rgba { unsigned char r, g, b, a; };
extern "C" { extern float lbl_80345A84[], lbl_80345A88[], lbl_80345A8C[]; int fn_802A0DD4(int, Rgba*, int, float, float, float); }
// Create the reddish (0x80, 0x20, 0x20) light used by fn_8000BC5C.
extern "C" void fn_8000BCB8(S32* out) {
    Rgba c;
    *(U32*)&c = 0x80000000;
    c.g = 0x20;
    c.b = 0x20;
    c.a = 0xff;
    *out = fn_802A0DD4(2, &c, 0, lbl_80345A84[0], lbl_80345A88[0], lbl_80345A8C[0]);
}
