#include "port/types.h"
extern "C" void* Memmove(void*, const void*, U32) asm("memmove");
extern "C" void* Memset(void*, int, U32) asm("memset");
extern "C" void* memcpy(void*, const void*, ...);
struct A { GP(S32) d; S32 n; S32 cap; S32 grow; S32 clr; void Insert(int at, const S32& v) { if (n == cap) { S32 sz = (n + grow) * 4; S32* nd = (S32*)PORT_NEW_ARR(char, sz); if (!nd) return; if (d) { memcpy(nd, d, at * 4); if (d) PORT_DELETE((S32*)d); } d = nd; cap = cap + grow; if (clr) Memset((char*)nd + at * 4, 0, sz - at * 4); } S32* q = d + at; if (n - at) Memmove(q + 1, q, (n - at) * 4); d[at] = v; n++; } };
extern "C" S32 fn_802AB650(char*, int);
extern "C" void fn_80098404(char* p, int i) { S32 v = fn_802AB650(p, i); A* a = PORT_PTR(A, fn_802AB650(p, i)); a->Insert(a->n, v); }
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x92600000=0x92700000,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=1
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x92600000=0,0x92600004=4,0x92600008=4,0x9260000c=4,0x92600010=0
// ppcdiff-run: PPC_RET=fn_802AB650=0x92600000 PPC_POKE=0x92600000=0x92700000,0x92600004=2,0x92600008=4
