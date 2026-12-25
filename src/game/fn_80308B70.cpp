#include "port/types.h"
extern "C" void TuningTable__Destroy(char*, int);
extern "C" void fn_80308B70(char* p, int a) { TuningTable__Destroy(p, a); }
