#include "port/types.h"
extern "C" {
int fn_802A5C14(void* p, int i);
int fn_8023D0B8(void* o);
}
// Sums the four channel values of the owner plus the object's own.
extern "C" int fn_8023D0C0(char* o)
{
    int sum = 0;
    char* p = PORT_F(char*, o, 0x80);
    for (int i = 0; i < 4; i++) sum += fn_802A5C14(p, i);
    return fn_8023D0B8(o) + sum;
}
