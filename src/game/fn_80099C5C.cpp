#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct Flags { U32 v; Flags() {} Flags(const Flags& o) : v(o.v) {} Flags operator|(const Flags& o) const { Flags r(*this); r.v |= o.v; return r; } void operator|=(const Flags& o) { v |= o.v; } };
struct V { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS8(d) VS8(e) VS5(f) virtual void F(); };
struct Vec { F32 x, y, z; void Zero() { x = 0.0f; y = 0.0f; z = 0.0f; } };
extern "C" const S32 lbl_8040706C;
extern "C" const Flags lbl_80405C00, lbl_80405BE8;
extern "C" S32 fn_800875B8(char*);
struct O { char p0[0x10]; Flags f10; char p1[8]; Flags f1c; char p2[0x128 - 0x20]; S32 f128; char p3[0x1fc - 0x12c]; S32 id; char p4[0x5cc - 0x200]; S32 f5cc, f5d0, f5d4, f5d8, f5dc, f5e0, f5e4, f5e8, f5ec; char p5[0x618 - 0x5f0]; S32 f618; F32 f61c; S32 f620; Vec f624; char p6[0x63c - 0x630]; S32 f63c; F32 f640; S32 f644; };
extern "C" void fn_80099C5C(O* p) { p->f5e0 = 0; p->f5dc = 0; p->f5ec = 0; if (p->f5d4) { ((V*)p)->F(); p->id = fn_800875B8((char*)p + 0x1b8); } p->f5cc = 0; p->f618 = 0; p->f61c = 0.65f; p->f620 = 0; p->f624.Zero(); p->f63c = 0; p->f640 = 0.0f; p->f644 = 0; p->f10 |= lbl_80405C00;  p->f128 = lbl_8040706C;  p->f1c = p->f1c | lbl_80405BE8; }
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x5d4=0,a1+0x5d8=1
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x5d4=1,a1+0x5d8=0
