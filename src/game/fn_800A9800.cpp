#include "port/types.h"
#include "game/vtab.h"
struct O { VS8(a) VS6(b) virtual char* F14(); VS1(c) virtual char* F16(); };
extern "C" void CollisionVolumeSet__DebugDraw(char*, int);
extern "C" void fn_80229490(char*, int);
extern "C" void fn_80280830(char*);
extern "C" void fn_800A9800(char* p) { O* o = PORT_F(GP(O), p, 0x98); if (o) { if (o->F16()) CollisionVolumeSet__DebugDraw(o->F16(), 1); else if (o->F14()) fn_80229490(o->F14(), 0); } if (PORT_F(GP(char), p, 0xa4)) fn_80280830(PORT_F(GP(char), p, 0xa4)); }
