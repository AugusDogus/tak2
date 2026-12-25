#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
void* dblLoad(const char*, int, int);   // find resource
void Database__SetPersistent(void*, int);
int AnimScript__LoadThread(void*, int, const char*, int, int);
}
struct Loader { char d[0x1d0]; };

// Load a data file and run the 0x25 loader over it.
extern "C" int fn_80053CB8(void*, const char* name) {
    Database__SetPersistent(dblLoad(name, 0, 0), 1);
    Loader l;
    AnimScript__LoadThread(&l, 3, name, 0x25, 0);
}
