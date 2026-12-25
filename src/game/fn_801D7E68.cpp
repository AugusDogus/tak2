#include "port/types.h"
extern "C" {
extern F32 lbl_8037C91C[];
char* ts_PopActor(void* o, int ch, int stop);
void CActor_MarkForDeath(char* p, float v);
}
// When the entry exists and is not in its idle state (+0x8c set and +0x90 <= 0), triggers CActor_MarkForDeath with the default value.
extern "C" void Actor__MarkActorForDeath(void* o, int ch)
{
    char* p = ts_PopActor(o, ch, 0);
    if (p) {
        int idle = 0;
        if (PORT_F(S32, p, 0x8c) != 0 && PORT_F(S32, p, 0x90) <= 0) idle = 1;
        if (!idle) CActor_MarkForDeath(p, lbl_8037C91C[0]);
    }
}
