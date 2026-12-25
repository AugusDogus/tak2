#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
extern float lbl_803467D4[];
}

struct State { F32 w; S32 x, y; };
struct Comp {
    char pad[0x18];
    State e[33];
    char pad2[0xc];
    S32 cur;
    S32 f1b4;
    S32 next;
    float Weight(int v) { return e[v].w; }
    int Active(int v) { return cur == v || next == v || !(Weight(v) <= lbl_803467D4[0]); }
};

// Script (object, v): the weight of state v of the object's +0x5bf8 component as an int when v
// is current or weighted, else 0.
extern "C" void fn_80019D08(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    int r = 0;
    if (F(Comp*, o, 0x5bf8)->Active(v)) r = (int)F(Comp*, o, 0x5bf8)->Weight(v);
    fn_802AB564(a, b, r);
}
