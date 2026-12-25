#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void CActor_MarkForDeath(char* p, float v);
}
// Sets the entry's value (+0x114): mode 0 only lowers it, mode 1 always sets it; an entry that is not idle gets CActor_MarkForDeath instead.
extern "C" void Actor__MarkActorForDeathDelay(char* o, int ch)
{
    int mode = ts_PopInt(o, ch);
    float v = ts_PopFloat(o, ch);
    char* p = ts_PopActor(o, ch, 0);
    if (p) {
        int idle = 0;
        if (PORT_F(S32, p, 0x8c) != 0 && PORT_F(S32, p, 0x90) <= 0) idle = 1;
        if (!idle) {
            CActor_MarkForDeath(p, v);
        } else if (mode == 0) {
            if (v < PORT_F(F32, p, 0x114)) PORT_F(F32, p, 0x114) = v;
        } else if (mode == 1) {
            PORT_F(F32, p, 0x114) = v;
        }
    }
}
