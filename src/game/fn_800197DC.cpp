#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_8011BC54(void*, int, int, float);
}

struct Comp {
    char pad[0x18];
    struct { F32 w; S32 x, y; } e[34];
    S32 cur, unk1b4, next;
    // v is one of the two current states, or has a positive weight
    bool Active(int v) { return cur == v || next == v || e[v].w > 0.0f; }
};

// Script (object, v): fn_8011BC54(component, v, 0, 1.0) when v is one of the component's two
// current states or its weight for v is positive.
extern "C" void fn_800197DC(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    if (F(Comp*, o, 0x5bf8)->Active(v)) fn_8011BC54(F(void*, o, 0x5bf8), v, 0, 1.0f);
}
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=3,0x927001b8=0,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=3,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0x3f800000
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0
// ppcdiff-run: PPC_RET=fn_802AB650=3,fn_801D5FBC=0x92600000 PPC_POKE=0x92605bf8=0x92700000,0x927001b0=0,0x927001b8=0,0x9270003c=0xbf800000
