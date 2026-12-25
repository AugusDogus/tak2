#include "port/types.h"
extern "C" {
void* Sound__GetHandleVoice(void*);
int SfxPlayer__StopVoice(void*, GP(void)*);
int VoiceHandle__Destroy(void*, int);            // release
}
// Release a parameter handle (through its program when it has one) and clear it.
extern "C" void SfxLoop_Stop(GP(void)* ph)
{
    if (*ph) {
        void* p = Sound__GetHandleVoice(*ph);
        if (p) SfxPlayer__StopVoice(p, ph);
        else if (*ph) VoiceHandle__Destroy(*ph, 3);
        *ph = 0;
    }
}
