#include "port/types.h"
extern "C" {
void Voice3D__ApplySpatialization(int);
}
extern "C" void fn_80267D38(int pa3) { Voice3D__ApplySpatialization(pa3); }
