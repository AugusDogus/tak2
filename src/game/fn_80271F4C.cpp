#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void fn_802720AC(void* a);
int fn_80271F0C(int a, int b);
}
// Runs the base step then forwards the two arguments.
extern "C" int fn_80271F4C(void* a, int b, int c)
{
    fn_802720AC(a);
    return fn_80271F0C(b, c);
}
