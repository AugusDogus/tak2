#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);

int fn_8004E554(int);
}
struct Dinky {
    char pad[0xc4];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Refresh();   // +0x28
};

// Script: reload the selected characters' models (+0xf4/+0xf8) and refresh the dinky game.
extern "C" void DinkyTemple__StartDinkyGame(void) {
    int m = fn_8004E554(F(int, F(char*, gGame, 0xdc), 0x20));
    char* g = gGame;
    F(int, g, 0xf4) = m;
    if (F(int, g, 0xf0)) F(int, gGame, 0xf8) = fn_8004E554(F(int, F(char*, g, 0xdc), 0x24));
    F(Dinky*, gGame, 0xdc)->Refresh();
}
