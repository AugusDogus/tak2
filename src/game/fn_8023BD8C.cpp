#include "port/types.h"
extern "C" {
int fn_8023B9D0(void* o, int);
int fn_802AD408(int h);
}
// Queries the object handle unless the id is 0xff (then 0).
extern "C" int fn_8023BD8C(char* o, int id)
{
    if (id == 0xff) return 0;
    return fn_802AD408(fn_8023B9D0(o, id));
}
