#include "port/types.h"
struct TextWidget { char pad[0x1e0]; GP(S32) shadows; S32 nShadows; };
extern "C" void fn_8029F9D8(int);        // destroy sprite
// Destroy the drop-shadow sprites.
extern "C" void fn_802D8880(TextWidget* w)
{
    if (!w->shadows) return;
    for (int i = 0; i < w->nShadows; i++) {
        if (w->shadows[i]) fn_8029F9D8(w->shadows[i]);
        w->shadows[0] = 0;                   // (the original clears entry 0 every time)
    }
    if (w->shadows) delete[] w->shadows;
    w->shadows = 0;
    w->nShadows = 0;
}
