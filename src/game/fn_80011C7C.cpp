#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_801D5FBC(void*, void*, int);  // script object argument
char* fn_802AB73C(void*, void*, S32*);
char* fn_80191044(char*, const char*, int);   // strncpy
}

// Script (object, name): set the object's display name (32 chars at +0x80->+0x94 +0x20).
// The name string is not freed here.
extern "C" void fn_80011C7C(char* a, void* b) {
    char* o = fn_801D5FBC(a, b, 0);
    int own;
    char* name = fn_802AB73C(a, b, &own);
    if (name) {
        fn_80191044(F(char*, F(char*, o, 0x80), 0x94) + 0x20, name, 0x20);
        F(char*, F(char*, o, 0x80), 0x94)[0x3f] = 0;
    }
}
