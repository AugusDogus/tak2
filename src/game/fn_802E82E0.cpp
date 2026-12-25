// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"

extern "C" {
char* fn_802E84CC(float a, float b, float c, float d, float e);
void fn_802E9798(float value);

char* Render__CreateProjectedObject(float a, float b, float c, float d, float e, float f, float g) {
    char* obj = fn_802E84CC(c, d, e, f, g);
    F32* slot = (F32*)(obj + 252);
    float k = 0.0f;
    PORT_F(F32, obj, 252) = a;
    slot[2] = b;
    slot[1] = k;
    PORT_F(GP(void), obj, 364) = (void*)fn_802E9798;
    fn_802E9798(k);
    return obj;
}
}
