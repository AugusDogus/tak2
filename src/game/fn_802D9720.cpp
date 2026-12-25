// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void* fn_80273AA0(const char*, void*, int);
extern "C" int fn_802D9720(char* self, const char* name)
{
    char* vt = PORT_F(GP(char), self, 8);
    PORT_FNAT(void, (void*), vt, 0x24)(self + PORT_F(S16, vt, 0x20));
    void* res = fn_80273AA0(name, 0, 0);
    PORT_F(GP(void), self, 4) = res;
    if (res == 0)
        return 0;
    return 1;
}
