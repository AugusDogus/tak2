#include "port/types.h"
extern "C" int fn_801CED04(void* o, int name);
// Constructor: no file, then open `name`. Returns this.
extern "C" void* fn_801CEC8C(char* o, int name)
{
    PORT_F(S32, o, 0) = 0;
    fn_801CED04(o, name);
    return o;
}
