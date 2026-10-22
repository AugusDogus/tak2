#include "port/types.h"
extern "C" char lbl_803D5340[];
extern "C" void fn_801187FC(char*, int, int, int, int, int);
extern "C" void fn_801CA6EC(char*, int, int, char*, char*);
extern "C" void fn_8014233C(char* p) { U32 f = PORT_F(U32, p, 0x134); if (!(f & 4)) return; if (f & 0x200) return; PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x6364), 0x128) = PORT_F(S32, p, 0x130); PORT_F(U32, p, 0x134) |= 0x200; PORT_F(S32, PORT_F(GP(char), PORT_F(GP(char), p, 0), 0x6364), 0x4fc) = 1; fn_801187FC(PORT_F(GP(char), p, 0), 0x1801, 1, 0, 0, 1); char* g = PORT_F(GP(char), p, 0); char* x = PORT_F(GP(char), g, 0x6364); fn_801CA6EC(lbl_803D5340, 0x2001a, 0, g, x ? x + 0x194 : 0); }
