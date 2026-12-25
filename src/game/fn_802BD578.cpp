#include "port/types.h"
struct Render {
    char pad[0x10];
    S32 x10;
    char pad14[8];
    F32 x1c;
    S32 x20, x24, x28;
    unsigned char c2c, c2d, c2e, c2f;
    S32 x30;
    char pad34[8];
    GP(char) efb;                           // +0x3c
    S32 efbArg;                          // +0x40
};
extern "C" {
extern const F32 lbl_803849A8[];       // 0.0f
void GXCallDisplayList(char*, int);
}
// Forget cached render state (flags: 2 blend, 1 textures, 8 colour, 4 target).
extern "C" void TevMaterial__Bind(Render* r, int flags)
{
    if (flags & 2) {
        r->x1c = lbl_803849A8[0];
        r->x10 = 0;
        r->x20 = 0;
    }
    if (flags & 1) {
        r->x24 = 0;
        r->x28 = -1;
        r->x30 = -1;
    }
    if (flags & 8) {
        r->c2c = 0;
        r->c2d = 0;
        r->c2e = 0;
        r->c2f = 0;
    }
    if (flags & 4) GXCallDisplayList(r->efb, r->efbArg);
}
