#include "port/types.h"
extern "C" {
int fn_8023B9D0(void* o, int);
void Bone__SetHidden(int a, int b);
}
// Applies the value to the object's handle unless the id is 0xff.
extern "C" void fn_8023BD50(char* o, int id, int v)
{
    if (id != 0xff) Bone__SetHidden(fn_8023B9D0(o, id), v);
}
