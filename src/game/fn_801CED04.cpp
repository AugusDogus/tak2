#include "port/types.h"
extern "C" {
void fn_801CED5C(void* o);
int fn_801BF5C4(int name, int a, int b);
}
// Open the file `name` into the reader (closing any previous one); true on success.
extern "C" int fn_801CED04(char* o, int name)
{
    fn_801CED5C(o);
    PORT_F(S32, o, 0) = fn_801BF5C4(name, 0, 1);
    return PORT_F(S32, o, 0) != 0;
}
