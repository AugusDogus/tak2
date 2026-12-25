#include "port/types.h"
extern "C" {
void Voice3D__ApplySpatialization(int);
}
extern "C" void fn_80267D18(int pa3) { Voice3D__ApplySpatialization(pa3); }
