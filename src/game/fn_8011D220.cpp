#include "port/types.h"
extern "C" GP(char) gConsole;
extern "C" int fn_801C26E8(char*, char*, char*, S32*, int, int, int, int);
extern "C" void AvatarConfig__RegisterIntSetting(GP(char)* t, S32* slot, char* name, int def, int mn, int mx, int flag) { *slot = def; if (*t) fn_801C26E8(gConsole, *t, name, slot, 0, 0, flag ? 0x10010 : -1, 0); }
