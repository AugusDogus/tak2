#include "port/types.h"
extern "C" {
extern F32 lbl_8037C940[];
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_80208F18(char* e, char* g, int b, float f);
}
// Clears the entry (when it exists) with the default value and alpha 0xff.
extern "C" void fn_801D8944(void* o, int ch)
{
    char* p = fn_801D5FBC(o, ch, 1);
    if (p) fn_80208F18(p, 0, 0xff, lbl_8037C940[0]);
}
