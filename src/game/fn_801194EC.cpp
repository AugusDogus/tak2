#include "port/types.h"
extern "C" char lbl_8035FEF4[];
extern "C" char lbl_8035FF00[];
extern "C" char lbl_8035FF0C[];
extern "C" char lbl_8035FF20[];
extern "C" void fn_80294BF0(char*);
extern "C" char* fn_80293088(char*, int, int, int, int, int, int, int, int);
extern "C" void fn_801C0BA4(char*, char*, char*);
extern "C" void fn_801C0E70(char*);
extern "C" void fn_801194EC(char* p, int a, int b) { if (PORT_F(GP(char), p, 0x6528)) fn_80294BF0(PORT_F(GP(char), p, 0x6528)); char* s = p + 0x652c; PORT_F(GP(char), p, 0x6528) = fn_80293088(lbl_8035FEF4, a, 0, b, 1, 0, 0, 0, -1); fn_801C0BA4(lbl_8035FF00, p, 0); if (PORT_F(S32, p, 0x652c)) fn_801C0E70(s); fn_801C0BA4(lbl_8035FF0C, p, s); s = p + 0x6530; if (PORT_F(S32, p, 0x6530)) fn_801C0E70(s); fn_801C0BA4(lbl_8035FF20, p, s); }
