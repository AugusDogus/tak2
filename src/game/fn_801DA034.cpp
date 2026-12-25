#include "port/types.h"
extern "C" {
extern F32 lbl_8037C980[];
float ts_PopFloat(void* o, int ch);
void fn_802060C4(char* g, float x, float y, float z, float w);
}
// Reads three channel floats and passes them with a constant and the owner's block to fn_802060C4.
extern "C" void Simple__RotateToZAngleRotVel(char* o, int ch)
{
    float a = ts_PopFloat(o, ch);
    float b = ts_PopFloat(o, ch);
    float c = ts_PopFloat(o, ch);
    fn_802060C4(PORT_F(char*, o, 0xc8), c, b, a, lbl_8037C980[0]);
}
