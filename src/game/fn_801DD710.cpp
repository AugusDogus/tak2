#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801E5C38(char* g, char* e);
}
// Passes the owner's block and the entry (looked up with stop = 1) to fn_801E5C38.
extern "C" void fn_801DD710(char* o, int ch)
{
    char* g = PORT_F(char*, o, 0xc8);
    fn_801E5C38(g, fn_801D5FBC(o, ch, 1));
}
