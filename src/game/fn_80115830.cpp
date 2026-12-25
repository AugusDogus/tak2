#include "port/types.h"
extern "C" void ClearTripTriggerFlag(char* p) { PORT_F(U32, p, 0x1dc) &= ~1; }
