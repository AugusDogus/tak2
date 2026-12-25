#include "port/types.h"
extern "C" char lbl_8036C5B0[];
extern "C" void SfxLoop_Stop(char*);
extern "C" void fn_80004404(char*, int);
extern "C" void fn_80161F8C(char*, int);
extern "C" void fn_8015AEC8(char*, int);
extern "C" void fn_80141144(char*, int);
extern "C" void fn_8012AA20(char*, int);
extern "C" void fn_8013027C(char* p, int f) { PORT_F(GP(char), p, 4) = lbl_8036C5B0; if (PORT_F(GP(char), p, 0x27e0)) delete[] PORT_F(GP(char), p, 0x27e0); if (PORT_F(S32, p, 0x297c)) SfxLoop_Stop(p + 0x297c); fn_80004404(p + 0x24c0, 2); fn_80161F8C(p + 0x1fb8, 2); if (PORT_F(GP(char), p, 0x1d54)) operator delete(PORT_F(GP(char), p, 0x1d54)); fn_8015AEC8(p + 0xac8, 2); fn_80141144(p + 0x988, 2); fn_8012AA20(p + 0x640, 2); if (f & 1) operator delete(p); }
