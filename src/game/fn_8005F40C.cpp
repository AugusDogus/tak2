#include "port/types.h"
extern "C" void BaseMenu_Transition(void*, float, int);
extern "C" float lbl_80350B34[];
// Close the box at +0x757d8 at once.
extern "C" void fn_8005F40C(char* s)
{
    BaseMenu_Transition(s + 0x757d8, lbl_80350B34[0], 0);
}
