#include "port/types.h"
extern "C" void fn_80305544(char*, int, int);
extern "C" void fn_803058C4(char*);
extern "C" void fn_80305AFC(char* p) { PORT_F(S32, p, 0x13c) = 1; PORT_F(GP(char), p, 0x140) = PORT_F(GP(char), p, 0x144) + 0x1f; PORT_F(GP(U8), p, 0x144)[3] = 0xff; PORT_F(GP(U8), p, 0x144)[4] = 0xff; PORT_F(GP(U8), p, 0x144)[5] = 0xff; PORT_F(GP(U8), p, 0x144)[6] = 0xff; PORT_F(GP(U8), p, 0x144)[0] = 0xff; PORT_F(GP(U8), p, 0x144)[1] = 0; PORT_F(GP(U8), p, 0x144)[9] = 0xff; PORT_F(GP(U8), p, 0x144)[10] = 0xff; PORT_F(GP(U8), p, 0x144)[7] = 0xff; PORT_F(GP(U8), p, 0x144)[8] = 0xff; PORT_F(GP(U8), p, 0x144)[2] = 0; if (PORT_F(U8, p, 0x134)) fn_80305544(p, PORT_F(U8, p, 0x134), 0); fn_803058C4(p); }
