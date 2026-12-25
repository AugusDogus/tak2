#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char* lbl_80404F64;              // game globals
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
}

struct Comp {
    char pad[0x18];
    struct { F32 w; S32 x, y; } e[34];
    S32 cur, unk1b4, next;
    // v is one of the two current states, or has a positive weight
    bool Active(int v) { return cur == v || next == v || e[v].w > 0.0f; }
};

// Script (object, v): 1 if v is one of the object's +0x5bf8 component states or has a positive
// weight.
extern "C" void fn_80019884(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    if (F(Comp*, o, 0x5bf8)->Active(v)) fn_802AB564(a, b, 1);
    else fn_802AB564(a, b, 0);
}
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=3,0x927001b8=0,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=3,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0x3f800000
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0xbf800000
