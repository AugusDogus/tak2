#include "port/types.h"
extern "C" int TableReader__Open(void* o, int name);
// Constructor: no file, then open `name`. Returns this.
extern "C" void* fn_801CEC8C(char* o, int name)
{
    PORT_F(S32, o, 0) = 0;
    TableReader__Open(o, name);
    return o;
}
