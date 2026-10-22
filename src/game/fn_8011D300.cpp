#include "port/types.h"
extern "C" GP(char) lbl_804056A0;
extern "C" void fn_801C3164(char*, char*, char*, F32*, int, int, int, int, float, float, float, float, float, float, float, float);
extern "C" void fn_8011D300(GP(char)* t, F32* slot, char* name, int flag, float x, float y, float z, float a, float b, float c, float d, float e) { slot[0] = x; slot[1] = y; slot[2] = z; if (*t) fn_801C3164(lbl_804056A0, *t, name, slot, 0, 0, flag ? 0x10010 : -1, 0, x, y, z, a, b, c, d, e); }
