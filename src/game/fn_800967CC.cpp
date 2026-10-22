#include "port/types.h"
struct M { S32 v, m; };
extern "C" M lbl_803C5E5C[];
extern "C" GP(char) lbl_80405778;
extern "C" char* fn_802AB650(char*, int);
extern "C" void fn_802AB564(char*, int, int);
extern "C" void fn_800967CC(char* p, int i) { char* o = fn_802AB650(p, i); int f; for (char* n = lbl_80405778; ; ) { n = PORT_F(GP(char), n, 0x14); if (!n) { f = 0; break; } if (o == PORT_F(GP(char), n, 0)) { f = 1; break; } } if (f && (PORT_F(S32, o, 0) & lbl_803C5E5C[0].m) == lbl_803C5E5C[0].v && PORT_F(S32, o, 0x5e0)) f = 0; fn_802AB564(p, i, f); }
