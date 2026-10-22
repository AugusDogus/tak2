#include "port/types.h"
extern "C" char lbl_8036E860[];
extern "C" void fn_80104D2C(char*);
extern "C" char* fn_80104CDC(char* p) { PORT_F(GP(char), p, 0xc) = lbl_8036E860; PORT_F(S32, p, 0) = 0; PORT_F(S32, p, 4) = 0; PORT_F(S32, p, 8) = 0; PORT_F(S32, p, 0x10) = 0; fn_80104D2C(p); return p; }
