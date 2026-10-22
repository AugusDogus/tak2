#include "port/types.h"
extern "C" void fn_80187B0C(char* o) { char* t = PORT_F(GP(char), o, 4); if (t && PORT_F(S16, o, 0xa)) PORT_FNAT(void, (char*), o, 0xc)(t + PORT_F(S16, o, 8)); }
