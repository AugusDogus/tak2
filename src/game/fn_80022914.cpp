#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

}

// Script (object): push the two-digit number at chars 9..10 of the object's model name.
extern "C" void DinkyDart__GetGroupFromName(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    signed char* s = (signed char*)(F(char*, F(char*, o, 0x80), 0x94) + 0x20);
    ts_PushInt(a, b, (s[9] - '0') * 10 + s[10] - '0');
}
