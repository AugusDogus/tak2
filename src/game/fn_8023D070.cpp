#include "port/types.h"
extern "C" {
void fn_80239CBC(void* p);
void fn_80280490(void* p);
}
// Updates the owner (+0xa0) and the controller (+0xa4) when present.
extern "C" void fn_8023D070(char* o)
{
    char* p = PORT_F(char*, o, 0xa0);
    if (p) fn_80239CBC(p);
    char* c = PORT_F(char*, o, 0xa4);
    if (c) fn_80280490(c);
}
