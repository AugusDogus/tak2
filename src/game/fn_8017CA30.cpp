#include "port/types.h"
#include "game/vtab.h"
struct V { char pad[0x198]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS8(f) VS8(g) VS8(h) VS8(i) VS8(j) VS8(k) VS8(l) VS8(m) VS8(n) VS8(o) VS2(q) virtual void F(int); };
extern "C" GP(char) lbl_80404F64;
extern "C" void fn_80131DD0(char*);
extern "C" void fn_8017CA30(char* p) { PORT_F(GP(V), lbl_80404F64, 0x388c)->F(0); fn_80131DD0(PORT_F(GP(char), p, 0xf0)); }
