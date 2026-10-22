#include "port/types.h"
extern "C" {
extern F32 lbl_8038B680[];
float fn_8018D35C(float);   // floor
}
// Split a*b into the cell index (floor), the index of the cell offset by lbl_8038B680, and the fraction in the cell.
extern "C" void fn_8030850C(float a, float b, S32* i, S32* j, F32* frac)
{
    float x = a * b;
    *i = (S32)fn_8018D35C(x);
    *j = (S32)fn_8018D35C(x + lbl_8038B680[0]);
    *frac = x - (float)*i;
}
