#include "port/types.h"
extern "C" GP(char) gWorld;
extern "C" void fn_8016D364(char*);
extern "C" void AnimScript__CallActorLabel(char*, int, int, int, int);
extern "C" void fn_8016C514(char* p, unsigned id, int b, int c) { if ((U16)id == 0x68) { fn_8016D364(p); AnimScript__CallActorLabel(PORT_F(GP(char), gWorld, 0x38f4) + 0x1c, 1, id, b, c); } }
