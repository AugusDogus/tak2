#include "port/types.h"
extern "C" char lbl_8035FF38[];
extern "C" char lbl_8035FF50[];
extern "C" void fn_801C0E70(char*);
extern "C" void fn_801C0BA4(char*, char*, char*);
extern "C" void fn_80119634(char* p) { if (PORT_F(S32, p, 0x652c)) fn_801C0E70(p + 0x652c); fn_801C0BA4(lbl_8035FF38, p, p + 0x652c); char* h = p + 0x6530; if (PORT_F(S32, p, 0x6530)) fn_801C0E70(h); fn_801C0BA4(lbl_8035FF50, p, h); }
