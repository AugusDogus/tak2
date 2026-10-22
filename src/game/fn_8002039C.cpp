#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

int fn_8004E554(int);
}
struct Dinky {
    char pad[0xc4];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Refresh();   // +0x28
};

// Script: reload the selected characters' models (+0xf4/+0xf8) and refresh the dinky game.
extern "C" void fn_8002039C(void) {
    int m = fn_8004E554(F(int, F(char*, lbl_80404EDC, 0xdc), 0x20));
    char* g = lbl_80404EDC;
    F(int, g, 0xf4) = m;
    if (F(int, g, 0xf0)) F(int, lbl_80404EDC, 0xf8) = fn_8004E554(F(int, F(char*, g, 0xdc), 0x24));
    F(Dinky*, lbl_80404EDC, 0xdc)->Refresh();
}
