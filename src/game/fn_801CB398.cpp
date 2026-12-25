#include "port/types.h"
extern "C" int fn_801CB600(void* o, int first, int a, int b, int c, int d, int e, int f);
// Forwards with the object's first word inserted as the second argument.
extern "C" int LoadContext__LoadActorMotion(char* o, int a, int b, int c, int d, int e, int f)
{
    return fn_801CB600(o, PORT_F(S32, o, 0), a, b, c, d, e, f);
}
