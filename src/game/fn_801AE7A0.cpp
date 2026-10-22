#include "port/types.h"
extern "C" char lbl_80379068[];
extern "C" char lbl_80379160[];
extern "C" void fn_801AE860(char*);
extern "C" void fn_801AE7A0(char* p, int f) { PORT_F(GP(char), p, 0) = lbl_80379068; fn_801AE860(p); PORT_F(GP(char), p, 0) = lbl_80379160; if (f & 1) delete p; }
