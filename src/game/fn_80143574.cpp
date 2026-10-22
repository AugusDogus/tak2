#include "port/types.h"
extern "C" F32 lbl_80363168[];
extern "C" void fn_801435F0(char*);
extern "C" void fn_80250BD4(char*, int);
extern "C" void fn_8020069C(char*);
extern "C" void fn_80143574(char* p) { PORT_F(S16, p, 0x64) = -1; fn_801435F0(p); PORT_F(F32, PORT_F(GP(char), p, 0x7c), 0x44c) = PORT_F(F32, p, 0x88); PORT_F(F32, p, 0x74) = lbl_80363168[0]; PORT_F(S32, p, 0x80) = PORT_F(S32, p, 0x7c); fn_80250BD4(PORT_F(GP(char), p, 0), 0); fn_8020069C(PORT_F(GP(char), p, 0x7c)); PORT_F(S32, p, 0x7c) = 0; PORT_F(S32, p, 0x78) = 0; PORT_F(S32, PORT_F(GP(char), p, 0), 0x28) = 0; }
