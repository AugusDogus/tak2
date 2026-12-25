#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
char* ts_PopActor(void*, void*, int);   // script object argument

}

// Script (object, yaw): set the object's yaw (+0x36c).
extern "C" void Avatar__SetHeading(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    F(float, o, 0x36c) = ts_PopFloat(a, b);
}
