#include "port/types.h"
extern "C" void fn_8005A134(void*, int, void*, S32*);
extern "C" void fn_8005A238(char* p, int on)
{
    fn_8005A134(p, on, p + 0x9470, (S32*)(p + 0x946c));
}
