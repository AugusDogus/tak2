#include "port/types.h"
#include "math/vec.h"
struct TId { U32 id, mask; };
extern "C" TId lbl_803C5D5C[]; extern "C" TId lbl_803C5D1C[]; extern "C" F32 lbl_803BF74C[]; extern "C" S32 lbl_80405B94; extern "C" F32 lbl_8035B248[]; extern "C" F32 lbl_8035B24C[];
static inline bool IsA(char* o, TId& t) { return (PORT_F(U32, o, 0) & t.mask) == t.id; }
extern "C" int fn_800AA484(char*); extern "C" void fn_800AB214(char*, char*, F32*, int); extern "C" void fn_80207ACC(char*, char*);
extern "C" void fn_800AB680(char* p, char* o) { U32 fl = PORT_F(U32, p, 0x538); if (fl & 0x80000) { int ok = 0; if (fl & 0x80) ok = IsA(o, lbl_803C5D5C[0]); if (fl & 0x100) { if (IsA(o, lbl_803C5D1C[0])) { int id; if (fn_800AA484(p) == -1 || ((id = PORT_F(S32, o, 0x1fc)) == fn_800AA484(p))) ok = 1; } } if (!ok) return; } if (++PORT_F(S32, p, 0x534) == 1) { if (!lbl_80405B94) { ((Vec3f*)lbl_803BF74C)->Set(lbl_8035B248[0], lbl_8035B24C[0], lbl_8035B248[0]); lbl_80405B94 = 1; } fn_800AB214(p, o, lbl_803BF74C, 0); } fn_80207ACC(p, o); }
// ppcdiff-run: PPC_POKE=a1+0x538=0,a1+0x534=0,0x80405B94=0
// ppcdiff-run: PPC_POKE=a1+0x538=0x80184,a1+0x534=0,0x80405B94=1
// ppcdiff-run: PPC_POKE=a1+0x538=0x80104,a1+0x534=5
