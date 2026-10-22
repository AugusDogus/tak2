#include "port/types.h"
extern "C" {
void fn_802069E0(void* o, float a, float b, float c, int id);
void fn_80206A54(void* o, float a, float b, float c, int id);
void fn_80206AC8(void* o, float a, float b, float c, int id);
}
// Starts the three channel ramps from the vector.
extern "C" void fn_80206B40(char* o, float b, float c, F32* v, int id)
{
    fn_802069E0(o, v[0], b, c, id);
    fn_80206A54(o, v[1], b, c, id);
    fn_80206AC8(o, v[2], b, c, id);
}
