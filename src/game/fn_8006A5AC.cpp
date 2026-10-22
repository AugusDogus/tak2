#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_80053F68(int);
void fn_80053FEC(char*, char*);
}
struct Pads { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual int Active(unsigned); virtual void v7(); virtual void v8(); virtual void v9();
    virtual char* Get(unsigned); };
extern "C" Pads* lbl_804055C4;
struct LevelInfo { char pad[0x10]; U32 players; };
struct Game { char pad[0x3a0]; GP(LevelInfo) info; };
static inline void Bind(int i)
{
    char* s = fn_80053F68(i);
    if (lbl_804055C4->Active(i)) {
        char* p = lbl_804055C4->Get(i);
        fn_80053FEC(s, p);
        F(int, p, 0xe0) = 1;
    } else
        fn_80053FEC(s, 0);
}
// Bind controller slots to pads: 0 and (in two-player games) 1 when active, 2 and 3 always.
extern "C" int fn_8006A5AC(Game* g)
{
    Bind(0);
    if (g->info->players > 1) Bind(1);
    int one = 1;
    char* p = lbl_804055C4->Get(2);
    fn_80053FEC(fn_80053F68(2), p);
    F(int, p, 0xe0) = one;
    p = lbl_804055C4->Get(3);
    fn_80053FEC(fn_80053F68(3), p);
    F(int, p, 0xe0) = one;
    return 1;
}
