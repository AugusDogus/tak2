#include "port/types.h"
extern "C" GP(char) lbl_8040572C;
extern "C" GP(char) lbl_80404EDC;
extern "C" void fn_80117C2C(char*, int);
extern "C" char* fn_8021467C(char*, int);
extern "C" void fn_800FC4D8(char*, unsigned);
extern "C" void fn_800557AC(char*);
extern "C" void fn_80121568(char*);
extern "C" void fn_8011F7F0(char* p) { fn_80117C2C(PORT_F(GP(char), p, 0), -1); fn_800FC4D8(fn_8021467C(lbl_8040572C + 0x70, 10), 0x5000000); fn_800557AC(lbl_80404EDC + 0x516c); if (PORT_F(S32, PORT_F(GP(char), p, 0xf0), 0x538)) fn_80121568(p); }
