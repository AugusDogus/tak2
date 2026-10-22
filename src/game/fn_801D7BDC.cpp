#include "port/types.h"
extern "C" {
int fn_802AB650(void* o, int ch);
void fn_802935D0(int h);
void fn_80293654(int h);
}
// Applies fn_802935D0 (flag set) or fn_80293654 to the handle in the channel.
extern "C" void fn_801D7BDC(char* o, int ch)
{
    int flag = fn_802AB650(o, ch) != 0;
    int h = fn_802AB650(o, ch);
    if (h) {
        if (flag) fn_802935D0(h);
        else fn_80293654(h);
    }
}
