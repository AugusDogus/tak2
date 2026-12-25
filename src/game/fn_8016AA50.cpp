#include "port/types.h"
extern "C" int Emitter__Deactivate(char*);
extern "C" void fn_8016AA50(char* p) { if (PORT_F(S32, p, 0) && PORT_F(GP(char), p, 4)) { PORT_F(S32, p, 0) = 0; Emitter__Deactivate(PORT_F(GP(char), p, 4)); } }
