#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5D1C[];
static inline bool Bad(char* o) { bool r = false; if (PORT_F(S32, o, 0x8c) && PORT_F(S32, o, 0x90) <= 0) r = true; return r; }
extern "C" int fn_8011E6B0(char* p, char* o) { if (Bad(o)) return 0; if ((PORT_F(S32, o, 0) & lbl_803C5D1C[0].m) == lbl_803C5D1C[0].v) { switch (PORT_F(S32, o, 0x1fc)) { case 0x2a: case 0x2f: case 0x43: case 0xd6: return 1; } } return 0; }
