#include "port/types.h"
extern "C" { int AmbientTrack__Copy(void* a, void* b); int AmbientTrack__Reset(void* a); void* AmbientTrack__HasRepeatDelay(void* a); void* AmbientMixer__ComputeNextTriggerTime(void* o, int a); void AmbientMixer__StartTrack(void* o, float f); float fn_80265698(void* a); void AmbientMixer__BeginFadeIn(void* o, int a, float f); extern const F32 lbl_80381D74[]; }
struct O { char pad[0xc]; S32 s; char pad2[0x98]; GP(void) pa8; };
extern "C" void AmbientMixer__SwitchToPendingTrack(O* o, int a) {
    char* b = (char*)o + 0x70;
    char* c = (char*)o + 0x38;
    AmbientTrack__Copy(c, b);
    AmbientTrack__Reset(b);
    void* x = AmbientTrack__HasRepeatDelay(c);
    if (x) {
        o->pa8 = AmbientMixer__ComputeNextTriggerTime(o, a);
        o->s = 2;
    } else {
        AmbientMixer__StartTrack(o, lbl_80381D74[0]);
        float f = fn_80265698(c);
        AmbientMixer__BeginFadeIn(o, a, f); // f1 = the previous call's float result (protoscan LEFTOVER, 2026-10-07)
        o->pa8 = x;
    }
}
