#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Slot { unsigned char count, max; char p2[2]; S32 loaded; F32 t; };
struct Stats { Slot s[0x43]; S32 cur; F32 time; S32 busy; };
extern "C" {
extern GP(char) gWorld;              // game globals
void fn_8005F40C(void*);
void fn_8005EF08(void*, int);
}

// Deselect the item.
extern "C" void fn_800557AC(Stats* p) {
    p->cur = 0;
    p->busy = 0;
    fn_8005F40C(F(void*, gWorld, 0x388c));
}
