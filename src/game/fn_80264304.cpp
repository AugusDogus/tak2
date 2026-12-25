#include "port/types.h"
extern "C" {
void SfxPlayer__Update(int);
}
extern "C" void fn_80264304(int pa3) { SfxPlayer__Update(pa3); }
