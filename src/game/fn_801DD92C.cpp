#include "port/types.h"
extern "C" char* fn_801D5FBC(void* o, int ch, int stop);
// Stores the entry in the owner's block (+0x588).
extern "C" void fn_801DD92C(char* o, int ch)
{
    char* e = fn_801D5FBC(o, ch, 0);
    PORT_F(char*, PORT_F(char*, o, 0xc8), 0x588) = e;
}
