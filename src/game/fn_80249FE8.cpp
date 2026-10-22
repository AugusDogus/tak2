#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_8024A03C(void* o);
void fn_8024AE10(void* o, float f, int a);
void fn_8024C530(void* o);
}
// Runs the three update steps (the second with the float and the integer argument).
extern "C" void fn_80249FE8(char* o, float f, int a)
{
    fn_8024A03C(o);
    fn_8024AE10(o, f, a);
    fn_8024C530(o);
}
