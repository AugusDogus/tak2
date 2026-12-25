#include "port/types.h"
extern "C" {
extern char lbl_803631B4[];
S32 fn_801450CC(char*);
void AvatarSetScriptVarFloat(char*, char*, float, int);
}
extern "C" void RopeSwingState(char* p)
{
    int t1 = fn_801450CC(p); AvatarSetScriptVarFloat(PORT_F(GP(char), p, 0), lbl_803631B4, (float)t1, 0);
}
