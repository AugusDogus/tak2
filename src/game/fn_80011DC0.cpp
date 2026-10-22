#include "port/types.h"
extern "C" {
void fn_802AB650(int, int);
}
extern "C" void fn_80011DC0(int pa3, int pa4) { fn_802AB650(pa3, pa4); }
