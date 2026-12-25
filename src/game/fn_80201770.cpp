#include "port/types.h"
extern "C" {
extern F32 lbl_8037D330[];
void fn_80200E94(void* o);
void fn_8024C648(void* m, void* l, int v);
void DynamicBoneChain__CollideAllWithBoxes(void* a, void* l);
void DynamicBoneChain__ApplyResults(void* m);
}
// In state 4 counts the timer (+0x604) down by dt and finishes at the limit; unless in state 3 refreshes the member.
extern "C" void fn_80201770(char* o, float dt)
{
    if (PORT_F(S32, o, 0x5ec) == 4) {
        float k = lbl_8037D330[0];
        float t = PORT_F(F32, o, 0x604) - dt;
        PORT_F(F32, o, 0x604) = t;
        if (!(t > k)) fn_80200E94(o);
    }
    if (PORT_F(S32, o, 0x630) != 3) {
        char* m = o + 0x40c;
        char* l = o + 0x588;
        fn_8024C648(m, l, 0);
        char* a = PORT_F(char*, m, 0x38);
        if (a) DynamicBoneChain__CollideAllWithBoxes(a, l);
        DynamicBoneChain__ApplyResults(m);
    }
}
