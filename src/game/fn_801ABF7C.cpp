#include "port/types.h"
extern "C" char lbl_80378E18[];
extern "C" char lbl_803791E8[];
extern "C" void fn_801C18FC(char*, int);
extern "C" void fn_8025B014(char*, int);
extern "C" void fn_801AE7A0(char*, int);
extern "C" void fn_801ABF7C(char* p, int f) { PORT_F(GP(char), p, 0x384) = lbl_80378E18; if (PORT_F(GP(char), p, 0x388)) delete[] PORT_F(GP(char), p, 0x388); if (PORT_F(GP(char), p, 0x6f8)) fn_801C18FC(PORT_F(GP(char), p, 0x6f8), 3); fn_8025B014(p + 0x4e0, 2); fn_801AE7A0(p + 0x480, 2); PORT_F(GP(char), p, 0x384) = lbl_803791E8; if (f & 1) delete p; }
