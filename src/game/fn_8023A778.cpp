#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void Profiler_Start(int v);
void Profiler_Stop(int v);
void DynamicBoneChain__Update(void* o, float f, int v);
}
struct Ob { char d[0x34]; VS6(a) virtual void Go(); };   // vptr at +0x34, slot 6
// Runs the action once (guarded by +0x188) inside the 0x1e scope; either the virtual (clearing the short at +2 of the record) or DynamicBoneChain__Update.
extern "C" void BoneChain__UpdateForBone(char* o, char* p)
{
    int z = PORT_F(S32, o, 0x188);
    if (!z) {
        Profiler_Start(0x1e);
        if (PORT_F(S32, p, 8) & 0x8000) {
            ((Ob*)o)->Go();
            PORT_F(S16, p, 2) = z;
        } else {
            DynamicBoneChain__Update(o, PORT_F(F32, o, 0x180), PORT_F(S32, o, 0x184));
        }
        Profiler_Stop(0x1e);
    }
}
