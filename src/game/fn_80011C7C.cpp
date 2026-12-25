#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);  // script object argument
char* ts_PopString(void*, void*, S32*);
char* strncpy(char*, const char*, int);   // strncpy
}

// Script (object, name): set the object's display name (32 chars at +0x80->+0x94 +0x20).
// The name string is not freed here.
extern "C" void Actor__SetInstanceName(char* a, void* b) {
    char* o = ts_PopActor(a, b, 0);
    int own;
    char* name = ts_PopString(a, b, &own);
    if (name) {
        strncpy(F(char*, F(char*, o, 0x80), 0x94) + 0x20, name, 0x20);
        F(char*, F(char*, o, 0x80), 0x94)[0x3f] = 0;
    }
}
