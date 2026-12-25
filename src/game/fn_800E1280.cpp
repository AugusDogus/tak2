#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct V { char pad[0x14]; VS3(a) virtual float F(V3*); };
extern "C" F32 lbl_8035D704[];
extern "C" char lbl_8035D6FC[];
extern "C" char* GetPathMgr(void);
extern "C" V* PathManager__FindPath(char*, char*, int);
extern "C" void fn_8026BB30(V*, int);
extern "C" float fn_800E1280(char* p) { float r = lbl_8035D704[0]; char* g = GetPathMgr(); if (g) { V* o = PathManager__FindPath(g, lbl_8035D6FC, -1); if (o) { fn_8026BB30(o, 1); V3 t = PORT_F(V3, p, 0x34); r = o->F(&t); } } return r; }
