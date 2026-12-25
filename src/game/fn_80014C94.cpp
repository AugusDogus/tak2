#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopString(void*, void*, S32*);
void fn_8009BD6C(void*, const char*);
}

// Script (name): fn_8009BD6C(caller, name).
extern "C" void Pickup__OverrideEmitter(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    int own;
    char* name = ts_PopString(a, b, &own);
    fn_8009BD6C(self, name);
    if (own && name) delete[] name;
}
