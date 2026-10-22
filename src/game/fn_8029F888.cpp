#include "port/types.h"
struct R { char pad[8]; S32 v; char pad2[0xc]; S32 h; };
extern "C" { extern GP(char) lbl_803D6F88[]; }
extern "C" int fn_8029F888(int h, int v)
{
    R* r = (R*)(lbl_803D6F88[0] + ((unsigned)h >> 16) * 0x94);
    if (r->h != h) return 0;
    r->v = v;
    return 1;
}
