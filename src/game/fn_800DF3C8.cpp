#include "port/types.h"
#include "math/vec.h"
#include "game/vtab.h"
struct V { VS5(a) virtual char* F(); };
extern "C" U32 lbl_80405708;
extern "C" int fn_80202138(char*);
extern "C" char* fn_80118788(Vec3f*);
extern "C" int fn_800DF3C8(char* p) { if (!fn_80202138(p)) return 0; Vec3f v = *(Vec3f*)(p + 0x34); char* o = fn_80118788(&v); V* t = o ? (V*)(o + 0x190) : 0; PORT_F(GP(V), p, 0x374) = t; if (t) { PORT_F(GP(char), p, 0x28) = t->F(); char* r = PORT_F(GP(V), p, 0x374)->F(); U32 m = lbl_80405708; PORT_F(GP(char), p, 0x378) = r; if (m) PORT_F(U32, r, 0x10c) |= m; } else { PORT_F(GP(V), p, 0x28) = t; PORT_F(GP(V), p, 0x378) = t; } return 1; }
// ppcdiff-run: PPC_RET=fn_80202138=1,fn_80118788=0
// ppcdiff-run: PPC_RET=fn_80202138=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=0x80405708=0
// ppcdiff-run: PPC_RET=fn_80202138=1 PPC_POKE=0x80405708=0x10
