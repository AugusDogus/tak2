#include "port/types.h"
extern "C" void fn_80293654(char*);
extern "C" void fn_8016AA50(char* p) { if (PORT_F(S32, p, 0) && PORT_F(GP(char), p, 4)) { PORT_F(S32, p, 0) = 0; fn_80293654(PORT_F(GP(char), p, 4)); } }
