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

struct Comp { char pad[0x18]; struct { float w; int x, y; } e[1]; };

// Script (object, v): the weight of state v of the object's +0x5bf8 component as an int when v
// is current or weighted, else 0.
extern "C" void fn_80019D08(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int v = fn_802AB650(a, b);
    char* c = F(char*, o, 0x5bf8);
    int r = 0;
    int hit = 0;
    if (F(int, c, 0x1b0) == v || F(int, c, 0x1b8) == v || !(((Comp*)c)->e[v].w <= lbl_803467D4[0])) hit = 1;
    if (hit) r = (int)F(Comp*, o, 0x5bf8)->e[v].w;
    fn_802AB564(a, b, r);
}
