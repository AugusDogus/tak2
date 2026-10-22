#include "port/types.h"
extern "C" const char lbl_8035E050[];
extern "C" int fn_8018E650(char*, const char*, ...);
extern "C" int fn_80190E70(char*);
extern "C" void fn_801CEB50(char*, char*, int);
extern "C" void fn_800E9F80(char* p, int i) { char buf[80]; fn_8018E650(buf, lbl_8035E050, PORT_F(GP(U16), p, 0x2c)[i]); fn_801CEB50(PORT_F(GP(char), p, 0), buf, fn_80190E70(buf)); }
