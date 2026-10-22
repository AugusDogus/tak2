#include "port/types.h"
struct G { U32 v; G() : v(0) {} G(const G& o) : v(o.v) {} G operator|(U32 x) const { G r; r.v = v | x; return r; } };
struct T { GP(char) name; char pad[0x5c]; };
extern "C" S32 lbl_80405068;
extern "C" GP(char) lbl_803BF67C[];
extern "C" T lbl_80358C2C[];
extern "C" char lbl_8034BB90[];
extern "C" F32 lbl_8035A240[];
extern "C" U32 lbl_80405BF8;
extern "C" U32 lbl_80405C0C;
extern "C" int fn_8009A760(int);
extern "C" char* fn_80099780(char*, char*, char*, char*, char*, int, float);
extern "C" char* fn_8009C264(int k, char* a, int b) { if (!lbl_80405068) { for (int i = 0; i <= 23; i++) { int j = fn_8009A760(i); if (j != -1) lbl_803BF67C[i] = lbl_80358C2C[j].name; else lbl_803BF67C[i] = 0; } lbl_80405068 = 1; } if (k > 23) return 0; char* n = lbl_803BF67C[k]; if (!n) return 0; char* o = fn_80099780(n, n, lbl_8034BB90, lbl_8034BB90, a, b, lbl_8035A240[0]); PORT_F(G, o, 0x1c) = PORT_F(G, o, 0x1c) | lbl_80405BF8 | lbl_80405C0C; return o; }
