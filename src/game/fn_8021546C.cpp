#include "port/types.h"
extern "C" {
extern F32 lbl_8037F010[];
void Camera__StartShake_80215320(void* o, float a, float b, float c);
}
// Calls Camera__StartShake_80215320 with the constant and the two arguments shifted.
extern "C" void fn_8021546C(char* o, float a, float b)
{
    Camera__StartShake_80215320(o, lbl_8037F010[0], a, b);
}
