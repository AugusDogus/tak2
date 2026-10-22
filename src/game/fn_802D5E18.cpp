#include "port/types.h"
struct Widget { char pad[0x170]; GP(GP(char)) layers; S32 nLayers; };
extern "C" {
void fn_8029F9D8(char*);                 // destroy sprite
void fn_801BB9E0(void*);                 // operator delete
}
// Destroy the widget's sprites.
extern "C" void fn_802D5E18(Widget* w)
{
    if (!w->layers) return;
    for (int i = 0; i < w->nLayers; i++) {
        if (w->layers[i]) fn_8029F9D8(w->layers[i]);
        w->layers[i] = 0;
    }
    fn_801BB9E0(w->layers);
    w->layers = 0;
    w->nLayers = 0;
}
