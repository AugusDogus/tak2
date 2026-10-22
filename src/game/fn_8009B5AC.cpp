#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS6(g) virtual int F(); };
static inline bool Has(char* p) { bool r = true; if (!PORT_F(S32, p, 0x3b8)) r = false; return r; }
extern "C" int fn_8009B5AC(char* p) { int s = PORT_F(S32, p, 0x1f8); if (s != -1) return s; if (!PORT_F(S32, p, 0x250)) return 0; if (PORT_F(U16, PORT_F(GP(char), p, 0x80), 2) & 1) return 0; if (PORT_F(S32, p, 0x5e0)) return 0; char* c = PORT_F(GP(char), p, 0x5dc); if (c && !(PORT_F(U32, c, 8) & 0x40)) return 5; if (PORT_F(S32, p, 0x538)) return 2; if (Has(p)) return 0; if (((V*)p)->F()) return 5; return 7; }
