#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument

}

struct Globals { char pad[0x3dc]; GP(char) players[2]; U32 count; };
struct PGlobals { char pad[0x3dc]; GP(char) players[2]; U32 count; char* Get(unsigned i) { return i < count ? players[i] : 0; } };
static inline char* Player(unsigned i) {
    return ((PGlobals*)lbl_80404F64)->Get(i);
}

// Script (i): player i (0 if absent).
extern "C" void fn_8001B99C(char* a, void* b) { fn_802AB564(a, b, (int)Player(fn_802AB650(a, b))); }
