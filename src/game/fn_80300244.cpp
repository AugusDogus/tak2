#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void* memcpy(void*, const void*, ...);
struct A { GP(S32) d; S32 n; S32 cap; S32 grow; S32 clr; void Insert(int at, const S32& v) { if (n == cap) { S32 sz = (n + grow) * 4; S32* nd = (S32*)operator new[](sz); if (!nd) return; if (d) { memcpy(nd, d, at * 4); if (d) operator delete(d); } d = nd; cap = cap + grow; if (clr) Memset((char*)nd + at * 4, 0, sz - at * 4); } S32* q = d + at; if (n - at) Memmove(q + 1, q, (n - at) * 4); d[at] = v; n++; } };
extern "C" void fn_80300244(char* p, S32 v) { A* a = PORT_F(GP(A), p, 0x144); a->Insert(a->n, v); }
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=1,0x92600000=0x92700000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=0,0x92600000=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x92500144=0x92600000,0x92600004=2,0x92600008=4,0x92600000=0x92700000
