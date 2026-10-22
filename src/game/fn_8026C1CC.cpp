#include "port/types.h"
#include "game/vtab.h"
extern "C" char* fn_8026C160(char* o, const char* name);
// The value (+4) of the slot with the given name.
extern "C" int fn_8026C1CC(char* o, const char* name)
{
    return PORT_F(S32, fn_8026C160(o, name), 4);
}
