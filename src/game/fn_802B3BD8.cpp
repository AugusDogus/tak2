// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_804060A0;
extern S32 lbl_80405860;
extern S32 lbl_80405864;
void VISetNextFrameBuffer(int p);
void VIFlush(void);
}
extern "C" void fn_802B3BD8(void)
{
    lbl_804060A0++;
    int b = lbl_80405860;
    lbl_80405864++;
    if (b) {
        VISetNextFrameBuffer(b);
        lbl_80405860 = 0;
        VIFlush();
    }
}
