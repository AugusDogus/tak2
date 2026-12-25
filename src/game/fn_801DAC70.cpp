#include "port/types.h"
extern "C" char* ts_PopActor(void* o, int ch, int stop);
// Clears the entry's pending marker (+0x24c).
extern "C" void Simple__UnlockEnvActive(void* o, int ch)
{
    PORT_F(S32, ts_PopActor(o, ch, 0), 0x24c) = 0;
}
