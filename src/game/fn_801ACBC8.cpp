#include "port/types.h"
#include "game/vtab.h"
struct C { char pad[0xe8]; VS7(a) virtual void F(int); };
struct Pad { VS1(a) virtual void F1(); virtual void F2(); VS6(b) virtual U32 F9(); virtual C* F10(U32); };
extern "C" GP(Pad) gInput;
extern "C" void OSSuspendThread(char*); extern "C" void GXAbortFrame(void); extern "C" void VISetBlack(int); extern "C" void VIFlush(void); extern "C" void VIWaitForRetrace(void); extern "C" void OSResetSystem(int, int, int);
extern "C" void fn_801ACBC8(char* p, int a, int b, int c) { OSSuspendThread(PORT_F(GP(char), p, 0x328)); GXAbortFrame(); VISetBlack(1); VIFlush(); VIWaitForRetrace(); if (gInput) { gInput->F1(); for (U32 i = 0; i < gInput->F9(); i++) { C* o = gInput->F10(i); if (o) o->F(1); } gInput->F2(); } VIWaitForRetrace(); OSResetSystem(a, b, c); }
