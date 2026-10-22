#include "port/types.h"
#include "game/vtab.h"
struct V3 { S32 x, y, z; };
struct B { char d[0x50]; };
struct V { char pad[4]; VS1(a) virtual void F(B*); };
extern "C" F32 lbl_80365154[];
extern "C" F32 lbl_80365158[];
extern "C" V3* fn_80168024(V3* out, char* q) { B b; PORT_F(S32, &b, 4) = 0; PORT_F(GP(V), PORT_F(GP(char), q, 8), 0x3f0)->F(&b); if (PORT_F(U8, &b, 0x22) != 0xff) *out = PORT_F(V3, &b, 0x14); else { float k = lbl_80365154[0]; F32* o = (F32*)out; o[2] = k; o[1] = lbl_80365158[0]; o[0] = k; } return out; }
// ppcdiff-run: PPC_VZERO=20
// ppcdiff-run: PPC_POKE=a2+8=0x92000000,0x920003f0=0x92001000,0x92001004=0x92002000,0x92002010=0,0x92002014=0x7e001000 PPC_AFTER=V@7e001000:a2+0x20=0x0000ff00
