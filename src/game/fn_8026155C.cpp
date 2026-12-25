#include "port/types.h"
extern "C" {
void AXFXReverbStdCallback(int, int);
}
extern "C" void fn_8026155C(int pa3, int pa4) { AXFXReverbStdCallback(pa3, pa4); }
