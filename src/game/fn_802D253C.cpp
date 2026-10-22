#include "port/types.h"
#include "game/vtab.h"
struct M { S32 w[85]; };
extern "C" void fn_802D253C(char* d, char* s)
{
    if (!s) return;
    *(M*)(d + 0x10) = *(M*)(s + 0x10);
}
