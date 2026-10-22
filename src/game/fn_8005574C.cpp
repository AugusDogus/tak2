#include "port/types.h"
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=a1+0x32c=0,0x80404F64=0x92400000,0x9240388c=0x92410000,0x92403890=0x92420000
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { unsigned char count, max; char p2[2]; S32 loaded; F32 t; };
struct Stats { Slot s[0x43]; S32 cur; F32 time; S32 busy; };
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
void fn_8005F40C(void*);
void fn_8005EF08(void*, int);
}

// Select the special item 9 with an explicit id (unless busy).
extern "C" void fn_8005574C(Stats* p, int id, int busy, float t) {
    if (p->busy) return;
    p->cur = 9;
    fn_8005EF08(F(void*, lbl_80404F64, 0x388c), id);
    p->time = t;
    p->busy = busy;
}
// ppcdiff-run: PPC_POKE=a1+0x220=0,0x80404F64=0x92400000 PPC_ARGS=a2=7,a3=1,f1=2.5
// ppcdiff-run: PPC_POKE=a1+0x220=1,0x80404F64=0x92400000 PPC_ARGS=a2=7,a3=0,f1=2.5
