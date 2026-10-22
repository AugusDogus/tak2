#include "port/types.h"
extern "C" char* fn_801E1D70(char* o);
// Returns fn_801E1D70(o) when the first word is set, otherwise 0.
extern "C" char* fn_801E1D38(char* o)
{
    if (PORT_F(S32, o, 0)) return fn_801E1D70(o);
    return 0;
}
