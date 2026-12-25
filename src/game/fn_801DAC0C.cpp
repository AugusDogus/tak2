#include "port/types.h"
extern "C" {
int ts_PopInt(void* o, int ch);
char* ts_PopActor(void* o, int ch, int stop);
void CSimple_UpdateCollisionMask(char* e);
}
// Records the flag (channel value != 0) and the pending marker in the entry, then runs CSimple_UpdateCollisionMask on it.
extern "C" void Simple__SetAndLockEnvActive(char* o, int ch)
{
    int flag = ts_PopInt(o, ch) != 0;
    char* e = ts_PopActor(o, ch, 0);
    PORT_F(S32, e, 0x250) = flag;
    PORT_F(S32, e, 0x24c) = 1;
    CSimple_UpdateCollisionMask(e);
}
