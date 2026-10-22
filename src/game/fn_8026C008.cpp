#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern GP(char) lbl_80406000;
void* fn_801BB8D8(unsigned n);   // operator new
char* fn_8026BEE0(void* o);
}
// Creates the global registry.
extern "C" void fn_8026C008(void)
{
    lbl_80406000 = fn_8026BEE0(fn_801BB8D8(0x9c));
}
