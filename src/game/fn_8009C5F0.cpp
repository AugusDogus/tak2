#include "port/types.h"
extern "C" char lbl_80369518[];
extern "C" char lbl_803694F8[];
extern "C" char lbl_803695C0[];
extern "C" void fn_8009FD68(char*);
extern "C" void fn_80201F68(char*, int);
extern "C" void fn_8009C5F0(char* p, int f) { PORT_F(GP(char), p, 0x190) = lbl_80369518; PORT_F(GP(char), p, 0x1ac) = lbl_803694F8; PORT_F(GP(char), p, 0x30) = lbl_803695C0; if (PORT_F(S32, p, 0x40c)) fn_8009FD68(p); fn_80201F68(p, f); }
