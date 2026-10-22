#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x18]; VS1(a) virtual void Call(int, int, int); };
extern "C" void fn_80093D1C(char* p) { ((V*)(p + 0x194))->Call(0x2000f, 0, 0); }
