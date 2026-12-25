#include "port/types.h"
struct O { char pad[0x37c]; S32 cur; F32 f; char pad2[4]; char tmr[1]; };
extern "C" {
void AXRegisterAuxACallback(void*, void*);
void AXFXReverbStdShutdown(void*);
void SoundDriver__LoadReverbPreset(O*);
void AXFXReverbStdInit(void*);
void fn_8026155C(void);
}
extern "C" int SoundDriver__SetReverbEnvironment(O* o, int a, float f)
{
    o->f = f;
    int cur = o->cur;
    if (cur != a) {
        if (cur) {
            AXRegisterAuxACallback(0, 0);
            AXFXReverbStdShutdown(o->tmr);
        }
        o->cur = a;
        if (!a) return 1;
        SoundDriver__LoadReverbPreset(o);
        AXFXReverbStdInit(o->tmr);
        AXRegisterAuxACallback((void*)fn_8026155C, o->tmr);
    }
    return 1;
}
