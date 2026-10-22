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

// Script (object, i, unused): actor short +0xa of the object's i-th actor record (+0x80 +0xf0).
extern "C" void fn_8001874C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int i = fn_802AB650(a, b);
    fn_802AB650(a, b);
    struct Actor { char pad[0xf0]; GP(char) rec[1]; };
    fn_802AB564(a, b, F(short, F(Actor*, o, 0x80)->rec[i], 0xa));
}
