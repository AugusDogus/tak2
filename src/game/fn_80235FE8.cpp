#include "port/types.h"
// Stores the value and clears the second word of the record.
extern "C" void fn_80235FE8(int a, int b, S32* r)
{
    r[0] = b;
    r[1] = 0;
}
