#include "port/types.h"
extern "C" char gEvents[];
extern "C" void SheepWearShrinkDave(char*);
extern "C" void SheepIsOff(char*);
extern "C" void CEventDispatcher_SendTo(char*, int, int, char*, int);
extern "C" void fn_8014200C(char* p, int k, int s) { switch ((U16)k) { case 0x2b: if (s != PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)) break; if (PORT_F(U32, p, 0x134) & 8) SheepWearShrinkDave(p); SheepIsOff(p); break; case 0x21: if (s != PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)) break; if (PORT_F(U32, p, 0x134) & 8) SheepWearShrinkDave(p); SheepIsOff(p); CEventDispatcher_SendTo(gEvents, 0x30021, 0, p, PORT_F(S32, PORT_F(GP(char), p, 0), 0x6364)); break; } }
