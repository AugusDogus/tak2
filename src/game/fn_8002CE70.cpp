#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

}
struct Elem18 { char d[0x18]; };
struct List18 {
    GP(Elem18) data;
    S32 count, cap, grow, clearOnFree, f14;
    List18(int n, int g, int z) {
        data = new Elem18[n];
        cap = n;
        grow = g;
        count = z;
        clearOnFree = z;
        f14 = z;
    }
};

// Script: push a new growable list of 0x18-byte entries (capacity 32, grow 8).
extern "C" void fn_8002CE70(char* a, void* b) {
    fn_802AB564(a, b, (int)new List18(0x20, 8, 0));
}
