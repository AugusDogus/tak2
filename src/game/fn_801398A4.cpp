#include "port/types.h"
extern "C" int fn_801150AC(char*, int);
extern "C" void TrackFeet_801398A4(char* p, int pa4) { PORT_F(S32, p, 0x28d4) = fn_801150AC(PORT_F(GP(char), p, 0), pa4) != 0; }
