#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct V { char pad[0x14]; VS1(a) virtual V3 F(float); };
extern "C" char lbl_8035D6FC[];
extern "C" char* GetPathMgr(void);
extern "C" V* PathManager__FindPath(char*, char*, int);
extern "C" void fn_800E11E8(char* p, float t) { char* r = GetPathMgr(); if (!r) return; V* o = PathManager__FindPath(r, lbl_8035D6FC, -1); if (!o) return; PORT_F(V3, p, 0x34) = o->F(t); }
