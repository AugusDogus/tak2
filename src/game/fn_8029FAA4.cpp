#include "port/types.h"
struct R { char pad[0x18]; S32 handle; };
struct G { char pad[0x18]; GP(R) head; };
extern "C" {
extern G lbl_803D6F84;
int EffectHandle__Release(int);
}
extern "C" void EffectHandle__ReleaseAll(void)
{
    while (lbl_803D6F84.head) EffectHandle__Release(lbl_803D6F84.head->handle);
}
