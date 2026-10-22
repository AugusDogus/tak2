#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void fn_802CDD90(void*, float, int);
// Close the second box (fade time 0.2).
extern "C" void fn_8005CB5C(char* s)
{
    fn_802CDD90(s + 0x118b0, 0.2f, 0);
}
