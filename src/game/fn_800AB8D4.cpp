#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0x3f800000,a1+0x518=0xbf800000,a1+0x4f0=0xbf800000,a1+0x538=0,a1+0x52c=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0xbf800000,a1+0x518=0x3f800000,a1+0x4f0=0xbf800000,a1+0x538=4,a1+0x52c=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x24c=0,a1+0x514=0xbf800000,a1+0x518=0xbf800000,a1+0x4f0=0xbf800000,a1+0x538=0x10000,a1+0x52c=0
extern "C" F32 lbl_8035B250[];
extern "C" void fn_8020B34C(char*);
extern "C" void fn_80207B68(char*);
extern "C" void fn_800AB8D4(char* p) { float k = lbl_8035B250[0]; U32 f; if (PORT_F(F32, p, 0x514) > k || PORT_F(F32, p, 0x4f0) > k || ((f = PORT_F(U32, p, 0x538)) & 0x40) && PORT_F(S32, p, 0x52c) || (f & 0x10000)) { if (!PORT_F(S32, p, 0x24c)) { PORT_F(S32, p, 0x250) = 1; fn_8020B34C(p); } } else fn_80207B68(p); }
