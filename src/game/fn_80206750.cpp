#include "port/types.h"
extern "C" {
void fn_8020669C(void* o, float f);
void fn_802066D8(void* o, float f);
void fn_80206714(void* o, float f);
}
// Sets the three components from the vector.
extern "C" void fn_80206750(char* o, F32* v)
{
    fn_8020669C(o, v[0]);
    fn_802066D8(o, v[1]);
    fn_80206714(o, v[2]);
}
