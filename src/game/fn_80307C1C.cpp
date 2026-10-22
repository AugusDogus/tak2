#include "port/types.h"
extern "C" char lbl_8038B4E0[];
extern "C" char lbl_80384500[];
extern "C" void fn_8029B3C8(char*, int);
extern "C" void fn_801BAC74(char*);
extern "C" void fn_80307C1C(char* p, int f) { PORT_F(GP(char), p, 0) = lbl_8038B4E0; fn_8029B3C8(PORT_F(GP(char), p, 0x40), 0); fn_801BAC74(PORT_F(GP(char), p, 0x40)); fn_801BAC74(PORT_F(GP(char), p, 0x44)); PORT_F(GP(char), p, 0) = lbl_80384500; if (f & 1) operator delete(p); }
