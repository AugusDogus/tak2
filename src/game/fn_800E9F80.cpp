#include "port/types.h"
extern "C" const char lbl_8035E050[];
extern "C" int sprintf(char*, const char*, ...);
extern "C" int strlen(char*);
extern "C" void TableFile__WriteToken(char*, char*, int);
extern "C" void fn_800E9F80(char* p, int i) { char buf[80]; sprintf(buf, lbl_8035E050, PORT_F(GP(U16), p, 0x2c)[i]); TableFile__WriteToken(PORT_F(GP(char), p, 0), buf, strlen(buf)); }
