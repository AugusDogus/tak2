#include "port/types.h"
struct P3 { S32 x, y, z; };
struct D { F32 a, b, c; S32 d; P3 e; S32 f, g; U32 b31 : 1; U32 b30 : 1; U32 rest : 30; };
extern "C" int fn_8012F9E8(char*);
extern "C" int fn_8012F9F0(char* p, D* d, int save) { if (save) { d->a = PORT_F(F32, p, 0x2e4); d->b = PORT_F(F32, p, 0x2e8); d->c = PORT_F(F32, p, 0x2ec); d->d = PORT_F(S32, p, 0x2f0); d->f = PORT_F(S32, p, 0x30c); d->g = PORT_F(S32, p, 0x310); d->b31 = PORT_F(S32, p, 0x318); d->b30 = PORT_F(S32, p, 0x31c); d->e = PORT_F(P3, p, 0x2f4); } else { PORT_F(F32, p, 0x2e4) = (float)d->b31; PORT_F(F32, p, 0x2e8) = d->b; PORT_F(F32, p, 0x2ec) = d->c; PORT_F(S32, p, 0x2f0) = d->d; PORT_F(S32, p, 0x30c) = d->f; PORT_F(S32, p, 0x310) = d->g; PORT_F(S32, p, 0x318) = d->b31; PORT_F(S32, p, 0x31c) = d->b30; PORT_F(P3, p, 0x2f4) = d->e; } return fn_8012F9E8(p); }
