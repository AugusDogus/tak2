#include "port/types.h"
extern "C" {
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_80200950(char* e, char* pos);
}
// Passes the entry and the owner's position (+0x34 of its block) to fn_80200950.
extern "C" void fn_801DE820(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    fn_80200950(e, PORT_F(char*, o, 0xc8) + 0x34);
}
