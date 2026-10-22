#include "port/types.h"
extern "C" {
void fn_802D3ED8(char*, int, int, int, int);
}
extern "C" void fn_802CE0A8(char* p, int pa4, int pa5, int pa6, int pa7) { fn_802D3ED8(p + 0x2d14, pa4, pa5, pa6, pa7); }
