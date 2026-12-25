#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; VS8(a) VS8(b) VS8(c) VS5(d) virtual void F(); };
extern "C" GP(char) gSurfaces;
extern "C" char lbl_80360ACC[];
extern "C" char lbl_80360AD8[];
extern "C" int CSurfaceTable_FindType(char*, char*, int);
extern "C" void fn_801245AC(V* p) { int z = 0; PORT_F(S32, p, 0x10) = z; p->F(); char* b = (char*)p + 0x54; PORT_F(GP(char), b, 0xe4) = (char*)p + 0x13c; PORT_F(GP(char), b, 0x30) = (char*)p + 0x14c; PORT_F(S32, p, 0x1c) = z; PORT_F(S32, p, 0xc) = z; PORT_F(S32, p, 0x14) = CSurfaceTable_FindType(gSurfaces, lbl_80360ACC, -1); PORT_F(S32, p, 0x18) = CSurfaceTable_FindType(gSurfaces, lbl_80360AD8, -1); }
