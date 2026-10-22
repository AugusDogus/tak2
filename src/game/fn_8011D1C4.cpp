#include "port/types.h"
extern "C" GP(char) lbl_804056A0;
extern "C" void fn_801C29D8(char*, char*, char*, F32*, int, int, int, int, float, float, float);
extern "C" void fn_8011D1C4(GP(char)* t, F32* slot, char* name, int flag, float def, float mn, float mx) { *slot = def; if (*t) fn_801C29D8(lbl_804056A0, *t, name, slot, 0, 0, flag ? 0x10010 : -1, 0, def, mn, mx); }
