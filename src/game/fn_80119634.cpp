#include "port/types.h"
extern "C" char lbl_8035FF38[];
extern "C" char lbl_8035FF50[];
extern "C" void SfxLoop_Stop(char*);
extern "C" int fn_801C0BA4(char*, char*, char*);
extern "C" void fn_80119634(char* p) { if (PORT_F(S32, p, 0x652c)) SfxLoop_Stop(p + 0x652c); fn_801C0BA4(lbl_8035FF38, p, p + 0x652c); char* h = p + 0x6530; if (PORT_F(S32, p, 0x6530)) SfxLoop_Stop(h); fn_801C0BA4(lbl_8035FF50, p, h); }
