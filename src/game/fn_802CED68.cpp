#include "port/types.h"
extern "C" {
void fn_802D7018(char*, int);
}
extern "C" void fn_802CED68(char* p, int pa4) { fn_802D7018(p + 0x5c80, pa4); }
