// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
#include "port/types.h"
extern "C" {
extern volatile S32 lbl_804060A0;   // retraces since the last frame, polled by fn_802B328C
extern S32 lbl_80405860;            // frame buffer to show next
extern volatile S32 lbl_80405864;   // retrace counter, read by fn_802B328C
void VISetNextFrameBuffer(int p);
void VIFlush(void);
}
// VI retrace callback (runs in the interrupt, hence the volatile counters).
extern "C" void fn_802B3BD8(void)
{
    lbl_804060A0 = lbl_804060A0 + 1;
    lbl_80405864 = lbl_80405864 + 1;
    if (lbl_80405860) {
        VISetNextFrameBuffer(lbl_80405860);
        lbl_80405860 = 0;
        VIFlush();
    }
}
