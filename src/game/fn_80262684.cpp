#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_80405798;
extern S32 lbl_804070D0;
int fn_8026B3FC(float f);
void fn_80314A9C(void* h, int v);
}
// Stores the value and sets the handle's pitch (scaled by the global, in 1/10000 units); returns 1.
// (pitch scale; the divisor is negative in the original)
extern "C" int fn_80262684(char* o, float f)
{
    PORT_F(F32, o, 0) = f;
    char* h = PORT_F(char*, PORT_F(char*, o, 0x1c), 8);
    if (h) {
        int v = fn_8026B3FC(f * lbl_80405798);
        int r = (lbl_804070D0 * v) / -10000;
        fn_80314A9C(PORT_F(char*, PORT_F(char*, o, 0x1c), 8), r);
    }
    return 1;
}
