#include "port/types.h"
extern "C" int fn_800B740C(char*);
extern "C" int fn_800B74C4(char*);
extern "C" int fn_800B751C(char*);
extern "C" int fn_800B75CC(char*);
extern "C" int fn_800B7704(char*);
extern "C" int fn_800B76AC(char*);
extern "C" int fn_800B6F84(char* p) { switch (PORT_F(S32, p, 0xa50)) { case 0x27: if (fn_800B740C(p)) return 1; break; case 0x28: if (fn_800B74C4(p)) return 1; break; case 0x1a: case 0x29: case 0x2c: if (fn_800B751C(p)) return 1; break; case 0x24: if (fn_800B75CC(p)) return 1; break; case 0x62: if (fn_800B7704(p)) return 1; break; case 0x26: if (fn_800B76AC(p)) return 1; break; case 0x2a: case 0x2b: return 1; } return 0; }
