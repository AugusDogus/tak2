#include "port/types.h"
#include "game/vtab.h"
extern "C" char* PathManager__FindGroup(char* o, const char* name);
// The value (+4) of the slot with the given name.
extern "C" int fn_8026C1CC(char* o, const char* name)
{
    return PORT_F(S32, PathManager__FindGroup(o, name), 4);
}
