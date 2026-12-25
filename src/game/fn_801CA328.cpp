#include "port/types.h"
extern "C" {
extern S32 lbl_80405788;
extern const F32 lbl_8037B09C[];
void fn_801CA128(void*);
void fn_801CA17C(void*);
int fn_80261180(char* g, int a2, void* on, void* off, void* user, int z, float f, float);
}
// Registers the on/off callbacks (fn_801CA128 / fn_801CA17C) with the global effect list, storing x as the base.
extern "C" int fn_801CA328(char* o, int a2, float x, float pf2)
{
    char* g = (char*)lbl_80405788 + 0xcc;
    PORT_F(F32, o, 0x10) = x;
    return fn_80261180(g, a2, (void*)fn_801CA128, (void*)fn_801CA17C, o, 0, lbl_8037B09C[0], pf2);
}
