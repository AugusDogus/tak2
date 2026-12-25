#include "port/types.h"
extern "C" const F32 lbl_80365DAC[];
extern "C" const F32 lbl_80365DB0[];
extern "C" void fn_80177C6C(char*, int);
extern "C" char* fn_80177B08(char* p, int a) {  char* p1; p1 = p; PORT_F(S32, p, 0x20) = a;     PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 0x24) = 0; PORT_F(S32, p, 0x2c) = 0; PORT_F(S32, p, 0x30) = 0; PORT_F(S32, p, 0x5c) = 0;   PORT_F(S32, p, 0x164) = 0; PORT_F(F32, p, 0x28) = lbl_80365DAC[0]; float o = lbl_80365DB0[0]; PORT_F(F32, p, 8) = o; PORT_F(F32, p, 0xc) = o; PORT_F(F32, p, 0x10) = o;  fn_80177C6C(p, 0); return p; }
