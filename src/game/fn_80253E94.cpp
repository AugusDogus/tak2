#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_8023DEF8(void* p, int a);
// Forwards the argument to three members.
extern "C" void fn_80253E94(char* o, int a)
{
    fn_8023DEF8(o + 0x14, a);
    fn_8023DEF8(o + 0x20, a);
    fn_8023DEF8(o + 0x38, a);
}
