#include "port/types.h"
static inline bool On(char* p) { bool r = true; if (!PORT_F(S32, p, 0x3b8)) r = false; return r; }
extern "C" int fn_8008CB64(char* p) { int v = PORT_F(S32, p, 0x1f8); if (v != -1) return v; if (!PORT_F(S32, p, 0x250)) return 0; if (!PORT_F(S32, p, 0x7b0)) return 0; if (On(p)) return 0; return 5; }
