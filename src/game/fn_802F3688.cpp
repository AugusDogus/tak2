#include "port/types.h"
extern "C" { void EffectHandle__ClearFrontPriorityForGroup(int a); void LensFlareElement__HideEffect(void* p); void EffectHandle__SetFrontPriorityForGroup(int a); int EffectHandle__SetFrontPriority(void* p); }
struct O { char pad[0x28]; GP(char) p28; U32 c2c; U32 c30; GP(void) p34; };
extern "C" unsigned LensFlare__SetEnabled(O* o, unsigned n) {
    if (o->c30 != n) {
        if (n) EffectHandle__ClearFrontPriorityForGroup(0x44);
        else {
            unsigned i = 0;
            if (n < o->c2c) {
                int off = 0;
                do { i++; LensFlareElement__HideEffect(o->p28 + off); off += 0x98; } while (i < o->c2c);
            }
            EffectHandle__SetFrontPriorityForGroup(0x44);
        }
        o->c30 = n;
    }
    if (o->c30 == 0) EffectHandle__SetFrontPriority(o->p34);
    return o->c30;
}
