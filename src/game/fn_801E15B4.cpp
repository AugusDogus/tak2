#include "port/types.h"
extern "C" {
char* ts_PopActor(void* a, int b, int c);
void BoneChainSet__ActivateAll(char* w);
}
// Calls BoneChainSet__ActivateAll on the widget at +0xa0 of the looked-up object.
extern "C" void Actor__DisableChains(char* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    char* w = PORT_F(char*, p, 0xa0);
    BoneChainSet__ActivateAll(w);
}
