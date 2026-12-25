#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" void BaseMenu_Transition(void*, float, int);
// Close the second box (fade time 0.2).
extern "C" void fn_8005CB5C(char* s)
{
    BaseMenu_Transition(s + 0x118b0, 0.2f, 0);
}
