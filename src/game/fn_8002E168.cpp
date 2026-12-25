#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {


int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);

}

// Script (object, check): 1 unless check is set and the object has flag 0x20000000 (+0x108).
extern "C" void Eagle__RestoreSelfAndTarget(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int check = ts_PopInt(a, b) != 0;
    int r = 1;
    if (check) { unsigned t1 = F(unsigned, o, 0x108) & 0x20000000; r = (t1) == 0; }
    ts_PushInt(a, b, r);
}
