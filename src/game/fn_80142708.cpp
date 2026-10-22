#include "port/types.h"
extern "C" char lbl_8036E1F8[];
extern "C" void fn_801C0E70(char*);
extern "C" void fn_80145A58(char*, int);
extern "C" void fn_80142708(char* p, int f) { PORT_F(GP(char), p, 4) = lbl_8036E1F8; if (PORT_F(S32, p, 0xc8)) fn_801C0E70(p + 0xc8); fn_80145A58(p + 0xe4, 2); if (f & 1) delete p; }
