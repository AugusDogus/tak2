#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8023DEF8(void* p, int a);
void fn_80246AA8(void* p, int a);
}
// Forwards the argument to four members.
extern "C" void fn_80253E3C(char* o, int a)
{
    fn_8023DEF8(o + 0x14, a);
    fn_8023DEF8(o + 0x2c, a);
    fn_8023DEF8(o + 0x44, a);
    fn_80246AA8(o + 0x80, a);
}
