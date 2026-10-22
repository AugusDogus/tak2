#include "port/types.h"
extern "C" {
void fn_802D259C(char*);
}
extern "C" void fn_8005F878(char* p) { fn_802D259C(p + 0x14f0); }
