#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* fn_80273AA0(const char*, int, int);   // find resource
void fn_802752C4(void*, int);
void fn_802A5348(void*, int, const char*, int, int);
}
struct Loader { char d[0x1d0]; };

// Load a data file and run the 0x26 loader over it.
extern "C" void fn_80053C60(void*, const char* name) {
    fn_802752C4(fn_80273AA0(name, 0, 0), 1);
    Loader l;
    fn_802A5348(&l, 0, name, 0x26, 0);
}
