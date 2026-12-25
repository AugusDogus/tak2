// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" void* dblLoad(const char*, void*, int);
extern "C" int DebugTextPager__LoadResource(char* self, const char* name)
{
    char* vt = PORT_F(GP(char), self, 8);
    PORT_FNAT(void, (void*), vt, 0x24)(self + PORT_F(S16, vt, 0x20));
    void* res = dblLoad(name, 0, 0);
    PORT_F(GP(void), self, 4) = res;
    if (res == 0)
        return 0;
    return 1;
}
