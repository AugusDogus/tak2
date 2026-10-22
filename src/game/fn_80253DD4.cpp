#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_80246A6C(void* o);
void fn_8023E12C(void* p);
}
// Refreshes the members.
extern "C" void fn_80253DD4(char* o)
{
    fn_80246A6C(o + 0x80);
    fn_8023E12C(o + 0x5c);
    fn_8023E12C(o + 0x50);
    fn_8023E12C(o + 0x44);
    fn_8023E12C(o + 0x38);
    fn_8023E12C(o + 0x2c);
    fn_8023E12C(o + 0x20);
    fn_8023E12C(o + 0x14);
}
