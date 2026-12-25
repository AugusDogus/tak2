#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { unsigned char count, max; char p2[2]; S32 loaded; F32 t; };
struct Stats { Slot s[0x43]; S32 cur; F32 time; S32 busy; };
extern "C" {
extern GP(char) gWorld;              // game globals
void fn_8005F40C(void*);
void fn_8005EF08(void*, int);
}

// Select the special item 9 with an explicit id (unless busy).
extern "C" void fn_8005574C(Stats* p, float t, int id, int busy) {
    if (p->busy) return;
    p->cur = 9;
    fn_8005EF08(F(void*, gWorld, 0x388c), id);
    p->time = t;
    p->busy = busy;
}
