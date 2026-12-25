#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals (+0x3dc players, +0x3e4 count)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);   // script object argument

}

struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((PGlobals*)gWorld)->Get(i);
}

// Script (i): player i (0 if absent).
extern "C" void Game__GetAvatarFromPlayerNum(char* a, void* b) { ts_PushInt(a, b, (int)Player(ts_PopInt(a, b))); }
