#include "port/types.h"
// Copies the fields of the record in a different order.
extern "C" void fn_802378E0(F32* d, F32* s)
{
    d[3] = s[5];
    d[0] = s[0];
    d[1] = s[2];
    d[2] = s[3];
}
