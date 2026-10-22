#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#define VTHIS(o, vo, d) ((char*)(o) + F(S16, F(GP(char), o, vo), d))
#define VFN(R, args, o, vo, d) PORT_FNAT(R, args, F(GP(char), o, vo), (d) + 4)
// level source (vptr at +0x60): entry 0x100 = entry count, 0x108 = entry i
static inline int Count(char* s) { return VFN(int, (char*), s, 0x60, 0x100)(VTHIS(s, 0x60, 0x100)); }
static inline char* Get(char* s, int i) { return VFN(char*, (char*, int), s, 0x60, 0x108)(VTHIS(s, 0x60, 0x108), i); }
struct Rec { S32 w[20]; };
extern "C" {
char* fn_80191044(void*, const void*, int);
void* memset(void*, int, unsigned);
void* memcpy(void*, const void*, ...);
void* memmove(void*, const void*, unsigned);
}
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=1,0x920000bc=4,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=1,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92201000=0x41424300,0x92201040=8,0x92201044=2,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9,0x92301048=0x44450000,0x92301088=4,0x9230108c=10
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=2,0x920000bc=2,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=2,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=3,0x920000bc=3,0x920000c0=4,0x920000c4=0,0x92200000=0x41424300,0x92200040=7,0x92200044=2,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=1 PPC_RETSEQ=V@93000108=0x92200000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=2,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=0,0x92200048=0x92300000
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x0,0x920000b8=0,0x920000bc=0,0x920000c0=2,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=1,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=0 PPC_RETSEQ=V@93000108=0 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=2,0x920000c0=2,0x920000c4=1
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=V@93000100=2 PPC_RETSEQ=V@93000108=0x92200000/0x92201000 PPC_POKE=0x92000000=0x92100000,0x92100060=0x92110000,0x92110100=0,0x92110104=0x93000100,0x92110108=0,0x9211010c=0x93000108,0x920000b4=0x92400000,0x920000b8=0,0x920000bc=1,0x920000c0=1,0x920000c4=1,0x92200000=0x41424300,0x92200040=7,0x92200044=3,0x92200048=0x92300000,0x92300000=0x44450000,0x92300040=3,0x92300044=9,0x92300048=0x44450000,0x92300088=4,0x9230008c=10,0x92300090=0x44450000,0x923000d0=5,0x923000d4=11,0x92201000=0x41424300,0x92201040=8,0x92201044=1,0x92201048=0x92301000,0x92301000=0x44450000,0x92301040=3,0x92301044=9
// ppcdiff-plain: off random sources return huge entry/record counts (step limit); the steered runs build the source, entries and the record array
extern "C" void fn_8025DC50(char* o)
{
    for (int i = 0; i < Count(F(GP(char), o, 0)); i++) {
        char* e = Get(F(GP(char), o, 0), i);
        if (!e)
            return;
        PORT_TEMP0(Rec, rec);
        memset(&rec, 0, 0x50);
        fn_80191044((char*)&rec + 4, e, 0x3f);
        F(S32, &rec, 0x44) = F(S32, e, 0x40);
        int n = F(S32, e, 0x44);
        F(S32, &rec, 0x48) = n;
        if (n > 0) {
            char* arr = new char[n * 0x8c];
            F(GP(char), &rec, 0x4c) = arr;
            if (!arr)
                return;
            memset(arr, 0, F(S32, &rec, 0x48) * 0x8c);
            for (int k = 0; k < F(S32, &rec, 0x48); k++) {
                char* d = F(GP(char), &rec, 0x4c) + k * 0x8c;
                char* ent = F(GP(char), e, 0x48) + k * 0x48;
                F(S32, d, 0) = 2;
                fn_80191044(d + 4, ent, 0x3f);
                F(S32, d, 0x88) = F(S32, ent, 0x44);
                F(S32, d, 0x44) = F(S32, ent, 0x40);
            }
            char* a = o + 0xb4;
            int idx = F(S32, a, 4);
            if (idx == F(S32, a, 8)) {
                int old = idx * 0x50;
                int nsz = (idx + F(S32, a, 0xc)) * 0x50;
                char* nd = new char[nsz];
                if (!nd)
                    continue;
                if (F(GP(char), a, 0)) {
                    memcpy(nd, F(GP(char), a, 0), old);
                    if (F(GP(char), a, 0))
                        delete F(GP(char), a, 0);
                }
                int cap = F(S32, a, 8) + F(S32, a, 0xc);
                int clr = F(S32, a, 0x10);
                F(GP(char), a, 0) = nd;
                F(S32, a, 8) = cap;
                if (clr)
                    memset(nd + old, 0, nsz - old);
            }
            Rec* at = (Rec*)(F(GP(char), a, 0) + idx * 0x50);
            int tail = F(S32, a, 4) - idx;
            if (tail)
                memmove(at + 1, at, tail * 0x50);
            *at = rec;
            F(S32, a, 4) = F(S32, a, 4) + 1;
        }
    }
}
