#include "port/types.h"
extern "C" GP(char) gConsole;
extern "C" int strncpy(char*, char*, int);
extern "C" int fn_801C307C(char*, char*, char*, char*, int, int, int, int);
extern "C" void AvatarConfig__RegisterStringSetting(GP(char)* t, char* slot, char* name, char* def, int len, int flag) { strncpy(slot, def, len); if (*t) fn_801C307C(gConsole, *t, name, slot, len, 0, flag ? 0x10010 : -1, 0); }
