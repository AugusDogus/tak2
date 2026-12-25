#include "port/types.h"
extern "C" {
void SfxLoop_Stop(char*);
}
extern "C" void AvatarStopLoopSfx(char* p) { SfxLoop_Stop(p + 0x6368); }
