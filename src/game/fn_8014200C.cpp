#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801422B4(char*);
extern "C" void fn_80142278(char*);
extern "C" void fn_801CA81C(char*, int, int, char*, int);
extern "C" void fn_8014200C(char* p, int k, int s) { switch ((U16)k) { case 0x2b: if (s != PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)) break; if (PORT_F(U32, p, 0x134) & 8) fn_801422B4(p); fn_80142278(p); break; case 0x21: if (s != PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)) break; if (PORT_F(U32, p, 0x134) & 8) fn_801422B4(p); fn_80142278(p); fn_801CA81C(lbl_803D5340, 0x30021, 0, p, PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)); break; } }
