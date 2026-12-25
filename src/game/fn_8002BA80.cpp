#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, int*);

}

// Script (object): set flag 0x02000000 (+0x10).
extern "C" void Protagonist__SetCategoryNoSupport(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(unsigned, o, 0x10) |= 0x2000000;
}
