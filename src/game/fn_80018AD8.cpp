#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Query {
    char pad[0x4];
    virtual void Get_pad0();
    virtual void Get(S32*);
};
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)lbl_80404F64;
    return i < g->count ? g->players[i] : 0;
}

// Script: 1 if player 0's +0x3bc query reports a nonzero value.
extern "C" void fn_80018AD8(char* a, void* b) {
    int v = 0;
    F(Query*, Player(0), 0x3bc)->Get(&v);
    if (v) fn_802AB564(a, b, 1);
    else fn_802AB564(a, b, 0);
}
