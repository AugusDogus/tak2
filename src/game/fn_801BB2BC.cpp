#include "port/types.h"
extern "C" {
void fn_801BADF4(int, int, int);
}
extern "C" void fn_801BB2BC(int pa3, int pa4, int pa5) { fn_801BADF4(pa3, pa4, pa5); }
