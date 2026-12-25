#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);   // script object argument

}

struct Query {
    char pad[0x4];
    virtual void Get_pad0();
    virtual void Get(S32*);
};
struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
static inline char* Player(unsigned i) {
    Globals* g = (Globals*)gWorld;
    return i < g->count ? g->players[i] : 0;
}

// Script: 1 if player 0's +0x3bc query reports a nonzero value.
extern "C" void Avatar__IsOnGround(char* a, void* b) {
    int v = 0;
    F(Query*, Player(0), 0x3bc)->Get(&v);
    if (v) ts_PushInt(a, b, 1);
    else ts_PushInt(a, b, 0);
}
