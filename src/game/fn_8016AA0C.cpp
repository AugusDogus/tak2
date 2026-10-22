#include "port/types.h"
extern "C" void fn_802935D0(char*);
extern "C" void fn_8016AA0C(char* p) { if (!PORT_F(S32, p, 0) && PORT_F(GP(char), p, 4)) { PORT_F(S32, p, 0) = 1; fn_802935D0(PORT_F(GP(char), p, 4)); } }
