#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802CEC00(char* o)
{
    char* p = o + 0x10000;
    void (*f)(int, int) = *(void (**)(int, int))(p - 0x5508);
    if (f) f(*(S32*)(p - 0x5544), *(S32*)(p - 0x5504));
}
