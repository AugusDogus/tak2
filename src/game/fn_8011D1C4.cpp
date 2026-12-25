#include "port/types.h"
extern "C" GP(char) gConsole;
extern "C" int fn_801C29D8(char*, char*, char*, F32*, int, int, int, int, float, float, float);
extern "C" void AvatarConfig__RegisterFloatSetting(GP(char)* t, F32* slot, char* name, float def, float mn, float mx, int flag) { *slot = def; if (*t) fn_801C29D8(gConsole, *t, name, slot, 0, 0, flag ? 0x10010 : -1, 0, def, mn, mx); }
