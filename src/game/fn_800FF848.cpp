#include "port/types.h"
extern "C" F32 lbl_8035EF40[];
extern "C" const char lbl_8035EF14[];
extern "C" char* fn_8026C034(void);
extern "C" char* fn_8026C3A4(char*, char*, int);
extern "C" void fn_801B77D8(const char*, ...);
extern "C" int fn_800FF848(char* p, char* name) { char* old = PORT_F(GP(char), p, 0x40); char* r = fn_8026C3A4(fn_8026C034(), name, -1); PORT_F(GP(char), p, 0x40) = r; if (!r) { PORT_F(GP(char), p, 0x40) = old; fn_801B77D8(lbl_8035EF14, name); return 0; } PORT_F(F32, p, 0x18) = lbl_8035EF40[0]; return 1; }
// ppcdiff-run: PPC_RET=fn_8026C3A4=0
