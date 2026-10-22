#include "port/types.h"
extern "C" F32 lbl_80361ADC[];
extern "C" void fn_8013DEC4(char*, float, float, float);
extern "C" void fn_8013E82C(char* p, float a, float b) { fn_8013DEC4(p, a, b, lbl_80361ADC[0]); }
