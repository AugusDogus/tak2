#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(char) lbl_80404EDC;
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);

}

// Script: push the two-player flag.
extern "C" void fn_80020600(char* a, void* b) {
    fn_802AB564(a, b, F(int, lbl_80404EDC, 0xf0));
}
