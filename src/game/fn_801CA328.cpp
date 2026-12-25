#include "port/types.h"
extern "C" {
extern S32 gSound;
extern const F32 lbl_8037B09C[];
void AvatarVoice__BeginStream(void*);
void fn_801CA17C(void*);
int fn_80261180(char* g, int a2, void* on, void* off, void* user, int z, float f, float);
}
// Registers the on/off callbacks (AvatarVoice__BeginStream / fn_801CA17C) with the global effect list, storing x as the base.
extern "C" int fn_801CA328(char* o, int a2, float x, float pf2)
{
    char* g = (char*)gSound + 0xcc;
    PORT_F(F32, o, 0x10) = x;
    return fn_80261180(g, a2, (void*)AvatarVoice__BeginStream, (void*)fn_801CA17C, o, 0, lbl_8037B09C[0], pf2);
}
