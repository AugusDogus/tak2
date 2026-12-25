#include "port/types.h"
#include "game/vtab.h"
extern "C" int fn_80262554(void* o, int v);
// When active (+0x20 == 1) stops the member (+8) and marks the object stopped (+0x20 = 2).
extern "C" void Voice__StopForRestart(char* o)
{
    if (PORT_F(S32, o, 0x20) == 1) {
        char* m = PORT_F(char*, o, 8);
        if (m) fn_80262554(m, 1);
        PORT_F(S32, o, 0x20) = 2;
    }
}
