#include "port/types.h"
extern "C" void fn_801BF954(int f, int off, int whence);
// Seek the file at +0 to its end... (whence 2, offset 0).
extern "C" void fn_801CEDB0(char* o)
{
    if (PORT_F(S32, o, 0)) fn_801BF954(PORT_F(S32, o, 0), 0, 2);
}
