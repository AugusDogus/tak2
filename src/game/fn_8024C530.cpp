#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803809F0[];
void DynamicBoneChain__ClearForces(void* p);
void fn_8023F858(void* o);
void fn_8024C5BC(void* o);
}
// Clears the per-entry vectors (+0x48 of each 0x6c entry), then refreshes the chain (+0x38) and the object.
extern "C" void DynamicBoneChain__ApplyResults(char* o)
{
    int i = 0;
    if (i < PORT_F(S32, o, 8)) {
        float k = lbl_803809F0[0];
        int off = 0;
        do {
            char* e = (char*)off;
            e += (int)PORT_F(char*, o, 0x3c);
            i++;
            e += 0x48;
            PORT_F(F32, e, 0) = k;
            off += 0x6c;
            PORT_F(F32, e, 4) = k;
            PORT_F(F32, e, 8) = k;
        } while (i < PORT_F(S32, o, 8));
    }
    char* c = PORT_F(char*, o, 0x38);
    if (c) DynamicBoneChain__ClearForces(c);
    fn_8023F858(o);
    fn_8024C5BC(o);
}
