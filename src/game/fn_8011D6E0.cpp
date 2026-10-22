#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[4]; virtual int F(int); };
extern "C" int fn_8011D6E0(char* p, int k, S32* a, S32* b) { if (k < 0) return 0; int q = k / PORT_F(S32, p, 0x20); if (q >= PORT_F(S32, p, 0x1c)) return 0; *a = PORT_F(GP(V), p, 0x14)->F(q); *b = PORT_F(GP(V), p, 0x18)->F(k - q * PORT_F(S32, p, 0x20)); return 1; }
