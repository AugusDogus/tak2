#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x5d4=0,a1+0x5d8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0
#include "game/vtab.h"
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(U32 x) const { G r; r.v = v | x; return r; } };
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f) virtual void F(); };
extern "C" F32 lbl_8035A06C[];
extern "C" F32 lbl_8035A070[];
extern "C" const S32 lbl_8040706C;
extern "C" const U32 lbl_80405C00;
extern "C" const U32 lbl_80405BE8;
extern "C" S32 fn_800875B8(char*);
extern "C" void fn_80099C5C(char* p) { PORT_F(S32, p, 0x5e0) = 0; PORT_F(S32, p, 0x5dc) = 0; PORT_F(S32, p, 0x5ec) = 0; if (PORT_F(S32, p, 0x5d4)) { ((V*)p)->F(); PORT_F(S32, p, 0x1fc) = fn_800875B8(p + 0x1b8); } PORT_F(S32, p, 0x5cc) = 0; PORT_F(S32, p, 0x618) = 0; PORT_F(F32, p, 0x61c) = lbl_8035A06C[0]; PORT_F(S32, p, 0x620) = 0; float k = lbl_8035A070[0]; F32* v = (F32*)(p + 0x624); v[0] = k; v[2] = k; v[1] = k; PORT_F(F32, p, 0x640) = k; PORT_F(S32, p, 0x644) = 0; PORT_F(S32, p, 0x63c) = 0; PORT_F(S32, p, 0x128) = lbl_8040706C; PORT_F(U32, p, 0x10) |= lbl_80405C00; PORT_F(G, p, 0x1c) = PORT_F(G, p, 0x1c) | lbl_80405BE8; }
