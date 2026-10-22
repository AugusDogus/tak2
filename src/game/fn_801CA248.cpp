#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
int fn_801CA098(void* o);
void fn_80260484(char* g);
}
// Command handler: kind 2 first stops the global effect when it is running, then releases the object.
extern "C" int fn_801CA248(char* o, int kind)
{
    if (kind == 2) {
        char* g = (char*)lbl_80405788 + 0xcc;
        bool run = PORT_F(S32, g, 0x80) != 0;
        if (run) fn_80260484(g);
    }
    return fn_801CA098(o);
}
