#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct V {
    char pad[0xc4];
    virtual void Call_pad0();
    virtual void Call();
};
extern "C" { extern GP(char) gGame; }
extern "C" void DinkyTemple__InitializeMiniGame() { F(V*, gGame, 0xdc)->Call(); }
