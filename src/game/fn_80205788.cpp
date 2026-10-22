#include "port/types.h"
extern "C" {
void fn_80205600(void* o, float a);
void fn_80205680(void* o, float a);
void fn_80205704(void* o, float a);
}
// Sets the three angles from the vector.
extern "C" void fn_80205788(char* o, F32* v)
{
    fn_80205600(o, v[0]);
    fn_80205680(o, v[1]);
    fn_80205704(o, v[2]);
}
