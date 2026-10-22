#include "port/types.h"
extern "C" char* fn_800D3B3C(char*);
extern "C" int fn_80190D44(char*, char*);
extern "C" int fn_800DA700(char* p, char* self, char* name) { for (int i = 0; i < PORT_F(S32, p, 8); i++) { char* e = PORT_F(GP(char), p, 4) + i * 0x18; char* o = fn_800D3B3C(PORT_F(GP(char), e, 0)); if (PORT_F(GP(char), PORT_F(GP(char), p, 4) + i * 0x18, 0) != self && o && !fn_80190D44(PORT_F(GP(char), PORT_F(GP(char), o, 0x80), 0x94) + 0x20, name)) return 1; } return 0; }
