#include "port/types.h"
extern "C" int Emitter__Activate(char*);
extern "C" void fn_8016AA0C(char* p) { if (!PORT_F(S32, p, 0) && PORT_F(GP(char), p, 4)) { PORT_F(S32, p, 0) = 1; Emitter__Activate(PORT_F(GP(char), p, 4)); } }
