#include "port/types.h"
extern "C" { extern char lbl_80382458[]; void* fn_80269408(void* a, void* o); void* fn_8026884C(void* n); void Voice__StopChannel(void* n); int VoiceHandle__Destroy(void* x, int a); void* SoundGroup__NextVoiceForPlayer(void* a, void* o, void* n); void fn_802640AC(void* o, int a); }
struct O { char pad[0x24]; GP(void) p24; char pad2[0x14]; GP(char) vt; };
extern "C" void ActorSfxPlayer__Destroy(O* o, int a) {
    o->vt = lbl_80382458;
    void* n = fn_80269408(o->p24, o);
    while (n) {
        void* x = fn_8026884C(n);
        Voice__StopChannel(n);
        if (x) VoiceHandle__Destroy(x, 3);
        n = SoundGroup__NextVoiceForPlayer(o->p24, o, n);
    }
    fn_802640AC(o, a);
}
