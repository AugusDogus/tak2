#include "port/types.h"
struct Widget { char pad[0x170]; GP(GP(char)) layers; S32 nLayers; };
extern "C" {
int EffectHandle__Release(char*);                 // destroy sprite
void Heap_Delete(void*);                 // operator delete
}
// Destroy the widget's sprites.
extern "C" void fn_802D5E18(Widget* w)
{
    if (!w->layers) return;
    for (int i = 0; i < w->nLayers; i++) {
        if (w->layers[i]) EffectHandle__Release(w->layers[i]);
        w->layers[i] = 0;
    }
    Heap_Delete(w->layers);
    w->layers = 0;
    w->nLayers = 0;
}
