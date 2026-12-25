#include "port/types.h"
extern "C" char* PropertyStream__ReadEnvName(char* o);
// Returns PropertyStream__ReadEnvName(o) when the first word is set, otherwise 0.
extern "C" char* fn_801E1D38(char* o)
{
    if (PORT_F(S32, o, 0)) return PropertyStream__ReadEnvName(o);
    return 0;
}
