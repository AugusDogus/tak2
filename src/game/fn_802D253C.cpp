#include "port/types.h"
#include "game/vtab.h"
struct M { S32 w[85]; };
extern "C" void Sphere__CopyProperties(char* d, char* s)
{
    if (!s) return;
    *(M*)(d + 0x10) = *(M*)(s + 0x10);
}
