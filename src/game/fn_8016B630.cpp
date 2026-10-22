#include "port/types.h"
extern "C" char lbl_8036ABF8[];
extern "C" void fn_801C0E70(char*);
extern "C" void fn_80177B80(char*, int);
extern "C" void fn_802D6D6C(char*, int);
extern "C" void fn_8016B630(char* p, int f) { PORT_F(GP(char), p, 4) = lbl_8036ABF8; fn_801C0E70(p + 0x98c); fn_801C0E70(p + 0x990); fn_801C0E70(p + 0x978); fn_801C0E70(p + 0x97c); fn_801C0E70(p + 0x984); fn_801C0E70(p + 0x988); fn_801C0E70(p + 0x980); fn_801C0E70(p + 0x994); fn_80177B80(p + 0xa5c, 2); fn_802D6D6C(p + 0x748, 2); fn_802D6D6C(p + 0x55c, 2); fn_802D6D6C(p + 0x370, 2); fn_802D6D6C(p + 0x184, 2); if (f & 1) operator delete(p); }
