#include "port/types.h"
extern "C" { extern S32 lbl_804070D0; void MIXSetAuxA(int a, int b); void MIXSetInput(int a, int b); int fn_8026B3FC(float f); }
struct O { char pad[0x37c]; S32 c37c; F32 f380; };
extern "C" int SoundDriver__ApplyReverbSend(O* o, int a, int b, int c) {
    if (a) {
        if (o->c37c == 0) MIXSetAuxA(a, lbl_804070D0);
        else {
            if (b) {
                int v = fn_8026B3FC(o->f380);
                MIXSetAuxA(a, lbl_804070D0 * v / -10000);
            } else MIXSetAuxA(a, lbl_804070D0);
            if (c == 0) MIXSetInput(a, lbl_804070D0);
        }
    }
    return 1;
}
