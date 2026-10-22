#include "port/types.h"
#include "game/vtab.h"
struct W { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS6(B) virtual void SetText(char*); };
struct V { char pad[0xc]; VS1(a) virtual void F(); };
extern "C" const char lbl_8035E230[];
extern "C" int fn_8018E650(char*, const char*, ...);
extern "C" void fn_800F0090(V* p, int n) { char buf[0x24]; n++; if (n <= 0) n = 1; int m = PORT_F(S32, p, 0x14); if (n > m) n = m; fn_8018E650(buf, lbl_8035E230, n, m); PORT_F(GP(W), p, 0x10)->SetText(buf); p->F(); }
