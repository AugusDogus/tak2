#include "port/types.h"
extern "C" {
void GXReadXfRasMetric(U32*, U32*, U32*, U32*);
void GXGetGPStatus(unsigned char*, unsigned char*, unsigned char*, unsigned char*, unsigned char*);
int OSReport(const char*, ...);
}
extern "C" void fn_802B3CE0(void)
{
    unsigned char junk, readIdle, cmdIdle;
    U32 xfBot0, xfTop0, r0Rdy0, suRdy0;
    U32 xfBot1, xfTop1, r0Rdy1, suRdy1;

    GXReadXfRasMetric(&xfBot0, &xfTop0, &r0Rdy0, &suRdy0);
    GXReadXfRasMetric(&xfBot1, &xfTop1, &r0Rdy1, &suRdy1);

    unsigned xfTopD = (xfTop1 - xfTop0) == 0;
    unsigned xfBotD = (xfBot1 - xfBot0) == 0;
    unsigned suRdyD = (suRdy1 - suRdy0) > 0;
    unsigned r0RdyD = (r0Rdy1 - r0Rdy0) > 0;

    GXGetGPStatus(&junk, &junk, &readIdle, &cmdIdle, &junk);
    OSReport("GP status %d%d%d%d%d%d --> ", readIdle, cmdIdle, xfTopD, xfBotD, suRdyD, r0RdyD);

    if (!xfBotD && suRdyD)
        OSReport("GP hang due to XF stall bug.\n");
    else if (!xfTopD && xfBotD && suRdyD)
        OSReport("GP hang due to unterminated primitive.\n");
    else if (!cmdIdle && xfTopD && xfBotD && suRdyD)
        OSReport("GP hang due to illegal instruction.\n");
    else if (readIdle && cmdIdle && xfTopD && xfBotD && suRdyD && r0RdyD)
        OSReport("GP appears to be not hung (waiting for input).\n");
    else
        OSReport("GP is in unknown state.\n");
}
