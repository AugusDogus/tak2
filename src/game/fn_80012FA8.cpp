#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* fn_802AB73C(void*, void*, S32*);
char* fn_801D5FBC(void*, void*, int);   // script object argument
int fn_800875B8(const char*);           // type id by name, -1 if none
char* fn_8002F040(S32*, int, void*, void*, int);   // best target of the listed types
void fn_802AB564(void*, void*, int);
}

// Script (type name, object): best target of that type for the caller relative to the object
// (flag 0).
extern "C" void fn_80012FA8(char* a, void* b) {
    int own;
    char* name = fn_802AB73C(a, b, &own);
    char* o = fn_801D5FBC(a, b, 0);
    char* self = F(char*, a, 0xc8);
    int type = fn_800875B8(name);
    char* r = fn_8002F040(&type, 1, self, o, 0);
    if (own && name) delete[] name;
    fn_802AB564(a, b, (int)r);
}
