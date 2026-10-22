#include "port/types.h"
struct P3 { S32 x, y, z; };
struct TId { U32 id, mask; };
struct S { GP(char) a; P3 c; P3 d; S32 r; };
extern "C" TId lbl_803C5D4C[]; extern "C" TId lbl_803C5D8C[]; extern "C" char lbl_803D5340[];
static inline bool IsA(char* o, TId& t) { return (PORT_F(U32, o, 0) & t.mask) == t.id; }
extern "C" void fn_801CA81C(char*, int, S*, char*, char*);
extern "C" int fn_8009B394(char* a, char* b, P3* c, P3* d) { PORT_TEMP0(S, s); S* ps = &s; s.a = a; s.c = *c; s.d = *d; s.r = 0; fn_801CA81C(lbl_803D5340, 0x30074, ps, a, b); if (!s.r) { if (IsA(b, lbl_803C5D4C[0])) { if (PORT_F(GP(char), b, 0x578)) fn_801CA81C(lbl_803D5340, 0x30074, ps, a, PORT_F(GP(char), b, 0x578)); } else if (IsA(b, lbl_803C5D8C[0])) { if (PORT_F(GP(char), b, 0x2bbc)) fn_801CA81C(lbl_803D5340, 0x30074, ps, a, PORT_F(GP(char), b, 0x2bbc)); } } return s.r; }
