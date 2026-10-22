#include "port/types.h"
extern "C" const char lbl_8035E040[];
extern "C" const char lbl_8035E04C[];
extern "C" int fn_80190C20(char*, const char*);
extern "C" int fn_801CEB2C(char*, char*, int);
extern "C" int fn_8018E730(char*, const char*, ...);
extern "C" int fn_800E9EE4(char* p, char* name, int i) { char buf[0x50]; S32 v; if (!fn_80190C20(name, lbl_8035E040) && fn_801CEB2C(PORT_F(GP(char), p, 0), buf, 0x50) > 0 && fn_8018E730(buf, lbl_8035E04C, &v) == 1) { PORT_F(GP(U16), p, 0x2c)[i] = ((U16*)&v)[1]; return 1; } return 0; }
