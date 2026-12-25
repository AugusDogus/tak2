#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopActor(void*, void*, int);   // script object argument
float ts_PopFloat(void*, void*);
int ts_PopInt(void*, void*);
extern float lbl_803466CC[], lbl_803466D0[];
char* ts_PopString(void*, void*, S32*);
char* fn_801D5A28(const char*);         // object by name
}

// Script (name): if the named object's +0x640 float is positive, set it to the reset value.
extern "C" void Pickup__ForceRespawnNextFrame(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    char* o = fn_801D5A28(name);
    if (o && F(float, o, 0x640) > lbl_803466CC[0]) F(float, o, 0x640) = lbl_803466D0[0];
    if (own && name) delete[] name;
}
