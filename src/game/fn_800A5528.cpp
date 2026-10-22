#include "port/types.h"
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x768=-1,a1+0x410=0,a1+0x414=0x92100000,a1+0x418=0x92200000
// ppcdiff-run: --sane PPC_ARGS=a1=0x92000000 PPC_POKE=a1+0x768=-1,a1+0x410=0,a1+0x414=0,a1+0x418=0x92200000
struct Blk { F32 s[4][2]; char g[0x10]; F32 d[4][2]; char r[0x90 - 0x50]; };
struct Pp { char pad[0x488]; Blk b[2]; };
extern "C" void fn_800A4D44(char*, char*);
extern "C" void fn_800A4A98(char*, char*);
extern "C" void fn_800A5528(char* p) { if (PORT_F(S32, p, 0x768) < 0) { for (int j = 0; j <= 1; j++) { Blk* b = &((Pp*)p)->b[j]; for (int k = 0; k < 2; k++) { b->d[0][k] = b->s[0][k]; b->d[1][k] = b->s[1][k]; b->d[2][k] = b->s[2][k]; b->d[3][k] = b->s[3][k]; } } PORT_F(F32, p, 0x570) = PORT_F(F32, p, 0x568); PORT_F(F32, p, 0x574) = PORT_F(F32, p, 0x56c); if (PORT_F(GP(char), p, 0x410)) fn_800A4D44(p, PORT_F(GP(char), p, 0x410) + 0x34); else if (PORT_F(GP(char), p, 0x414)) fn_800A4A98(p, PORT_F(GP(char), p, 0x414) + 0x34); } }
