#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0xe8]; VS3(a) virtual int F(); };
extern "C" char lbl_80378D9C[];
extern "C" char* CController_GetName(V* p) { if (!p->F()) return 0; return lbl_80378D9C; }
