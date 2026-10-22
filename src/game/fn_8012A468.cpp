#include "port/types.h"
extern "C" int fn_8012A23C(char*);
extern "C" void fn_80115880(char*, float);
extern "C" void fn_80118E08(char*);
extern "C" void fn_8012A468(char* p, float a, float b) { if (fn_8012A23C(p) && PORT_F(S32, PORT_F(GP(char), p, 0), 0x210) <= 2) { fn_80115880(PORT_F(GP(char), p, 0), -b); fn_80118E08(PORT_F(GP(char), p, 0)); } }
