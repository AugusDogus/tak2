#include "port/types.h"
extern "C" {
void fn_80205190(void* o, float);
void fn_802052A4(void* o, float f);
void fn_802053BC(void* o, float f);
}
// Applies the three channel setters.
extern "C" void fn_80205134(char* o, float a, float b, float c)
{
    fn_80205190(o, a);
    fn_802052A4(o, b);
    fn_802053BC(o, c);
}
