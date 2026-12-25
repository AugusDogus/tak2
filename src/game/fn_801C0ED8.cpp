#include "port/types.h"
extern "C" int VoiceHandle__Destroy(void*, int);   // release
extern "C" void fn_801C0ED8(GP(void)* ph)
{
    if (*ph) VoiceHandle__Destroy(*ph, 3);
    *ph = 0;
}
