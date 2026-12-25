#include "port/types.h"
#include "game/vtab.h"
struct P { char pad[0x54]; VS2(a) virtual int S2(); };
struct PP : P { };
struct Pn { char pad[0x54]; VS2(a) virtual int S2(); };
struct O { char pad[0x58]; S32 i58; char pad2[4]; S32 i60; };
extern "C" {
int fn_802684C0(Pn*);
S32* fn_80268488(Pn*);
void* fn_8025E3C4(S32*);
void* SoundChannel__Create(void*, int);
int SoundGroup__CountActiveChannels(O*);
int SoundGroup__ReclaimVoice(O*, Pn*);
void fn_802684D8(Pn*, void*);
void SoundChannel__Release(void*, void*);
int fn_802689F4(Pn*);
void SoundGroup__ReleaseVoice(O*, Pn*);
}
extern "C" int SoundGroup__StartVoice(O* o, Pn* p) {
    if (!p) return 0;
    if (fn_802684C0(p)) return 1;
    int k = *fn_80268488(p);
    void* y = fn_8025E3C4(fn_80268488(p));
    if (y) {
        void* z = 0;
        if (p->S2()) {
            z = SoundChannel__Create(y, k);
            if (z && SoundGroup__CountActiveChannels(o) < o->i58) goto take;
            o->i60 = o->i60 + 1;
            if (SoundGroup__ReclaimVoice(o, p)) {
            take:
                if (!z) {
                    z = SoundChannel__Create(y, k);
                    if (!z) goto done;
                }
                fn_802684D8(p, z);
                return 1;
            }
        }
        if (z) SoundChannel__Release(y, z);
    done:
        if (fn_802689F4(p)) SoundGroup__ReleaseVoice(o, p);
    }
    return 0;
}
