#include "port/types.h"
extern "C" char lbl_803D617C[];
extern "C" char* ts_PopString(char*, int, S32*);
extern "C" int ts_PopInt(char*, int);
extern "C" char* LightMgr__FindByName(char*, char*);
extern "C" void Light__EnableByName(char* p, int i) { int f = 1; S32 own; char* h = ts_PopString(p, i, &own); if (!ts_PopInt(p, i)) f = 0; char* o = LightMgr__FindByName(lbl_803D617C, h); if (!o) return; if (f) PORT_F(U32, o, 0x70) |= 1; else PORT_F(U32, o, 0x70) &= ~1; if (own && h) delete[] h; }
