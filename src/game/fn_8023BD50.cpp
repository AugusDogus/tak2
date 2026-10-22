#include "port/types.h"
extern "C" {
int fn_8023B9D0(void* o, int);
void fn_802AD37C(int a, int b);
}
// Applies the value to the object's handle unless the id is 0xff.
extern "C" void fn_8023BD50(char* o, int id, int v)
{
    if (id != 0xff) fn_802AD37C(fn_8023B9D0(o, id), v);
}
