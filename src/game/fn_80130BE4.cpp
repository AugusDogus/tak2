#include "port/types.h"
extern "C" GP(char) lbl_80404EDC;
extern "C" F32 lbl_80361610[];
extern "C" void fn_80086FA8(int, char*);
extern "C" void fn_8005559C(char*, int, float, int);
extern "C" void fn_80130A80(char*);
extern "C" void fn_80130BE4(char* p) { char* q = PORT_F(GP(char), p, 0); fn_80086FA8(PORT_F(S32, q, 0x64dc), q); fn_8005559C(lbl_80404EDC + 0x516c, 0, lbl_80361610[0], 0); fn_80130A80(p); }
