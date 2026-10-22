#include "port/types.h"
extern "C" {
void fn_802483EC(int, int);
}
extern "C" void fn_80248484(int pa3, int pa4) { fn_802483EC(pa3, pa4); }
