#include "port/types.h"
extern "C" { extern const F32 lbl_8038A52C[]; extern const F32 lbl_8038A530[]; }
struct P { S32 a, b; F32 c; char pad[0x14]; F32 d; F32 e; };
extern "C" P* fn_802F5978(P* p, int a) { p->a = a; p->b = 0; F32* q = &p->c; p->d = lbl_8038A52C[0]; p->c = lbl_8038A52C[0]; q[1] = lbl_8038A52C[0]; q[2] = lbl_8038A52C[0]; p->e = lbl_8038A530[0]; return p; }
