#include "port/types.h"
struct TId { U32 id, mask; };
extern "C" TId lbl_803C5D5C[]; extern "C" TId lbl_803C5D1C[]; extern "C" char lbl_803D5340[];
static inline bool IsA(char* o, TId& t) { return (PORT_F(U32, o, 0) & t.mask) == t.id; }
extern "C" int fn_800AA484(char*); extern "C" int fn_800AA468(char*); extern "C" void fn_801CA6EC(char*, int, int, char*, char*); extern "C" void fn_80207B1C(char*, char*);
extern "C" void fn_800AB7AC(char* p, char* o) { U32 fl = PORT_F(U32, p, 0x538); if (fl & 0x80000) { int ok = 0; if (fl & 0x80) ok = IsA(o, lbl_803C5D5C[0]); if (fl & 0x100) { if (IsA(o, lbl_803C5D1C[0])) { int id; if (fn_800AA484(p) == -1 || ((id = PORT_F(S32, o, 0x1fc)) == fn_800AA484(p))) ok = 1; } } if (!ok) return; } if (--PORT_F(S32, p, 0x534) <= 0) { if ((PORT_F(U32, p, 0x538) & 4) && fn_800AA468(p)) fn_801CA6EC(lbl_803D5340, fn_800AA468(p), 0, o, p + 0x194); PORT_F(S32, p, 0x534) = 0; } fn_80207B1C(p, o); }
