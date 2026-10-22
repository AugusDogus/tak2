#include "port/types.h"
extern "C" char lbl_8035FF68[];
extern "C" void fn_80119740(char*);
extern "C" void fn_801C0BA4(char*, char*, char*);
extern "C" void fn_80119700(char* p) { fn_80119740(p); fn_801C0BA4(lbl_8035FF68, p, p + 0x652c); }
