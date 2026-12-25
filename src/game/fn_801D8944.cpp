#include "port/types.h"
extern "C" {
extern F32 lbl_8037C940[];
char* ts_PopActor(void* o, int ch, int stop);
void fn_80208F18(char* e, char* g, int b, float f);
}
// Clears the entry (when it exists) with the default value and alpha 0xff.
extern "C" void Actor__DetatchActor(void* o, int ch)
{
    char* p = ts_PopActor(o, ch, 1);
    if (p) fn_80208F18(p, 0, 0xff, lbl_8037C940[0]);
}
