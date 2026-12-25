#include "port/types.h"
extern "C" int VoiceHandle__Destroy(void*, int);   // release
// Store handle h in *ph, or release it when there is nowhere to keep it.
extern "C" void Sound__StoreHandle(GP(void)* ph, void* h)
{
    if (ph) *ph = h;
    else if (h) VoiceHandle__Destroy(h, 3);
}
