#include "port/types.h"
extern "C" char* fn_801D5FBC(void* o, int ch, int stop);
// Clears the entry's pending marker (+0x24c).
extern "C" void fn_801DAC70(void* o, int ch)
{
    PORT_F(S32, fn_801D5FBC(o, ch, 0), 0x24c) = 0;
}
