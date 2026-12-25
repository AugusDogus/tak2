#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_804070D0;
int fn_8026B3FC(float f);
void MIXSetInput(void* h, int v);
}
// Sets the pitch of the handle (+0x1c0); returns 1.
extern "C" int AxStream__SetVolume(char* o, float f)
{
    char* h = PORT_F(char*, o, 0x1c0);
    if (h) {
        int v = fn_8026B3FC(f);
        int r = (lbl_804070D0 * v) / -10000;
        MIXSetInput(h, r);
    }
    return 1;
}
