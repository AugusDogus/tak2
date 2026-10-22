#include "port/types.h"
extern "C" GP(char) lbl_804056A0;
extern "C" void fn_80191044(char*, char*, int);
extern "C" void fn_801C307C(char*, char*, char*, char*, int, int, int, int);
extern "C" void fn_8011D27C(GP(char)* t, char* slot, char* name, char* def, int len, int flag) { fn_80191044(slot, def, len); if (*t) fn_801C307C(lbl_804056A0, *t, name, slot, len, 0, flag ? 0x10010 : -1, 0); }
