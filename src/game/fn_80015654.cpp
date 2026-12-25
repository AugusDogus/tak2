#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
char* ts_PopString(void*, void*, S32*);
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void* fn_801E18B4(void* mem, const char* name, int id);   // object constructor
}
struct Mem44 { char data[0x44]; };

// Script (name, unused int): construct a 0x44-byte object for name with the caller's actor id
// (+0x80 -> +0xc); returns it. The name string is freed after construction.
extern "C" void GetControlSurface(char* a, void* b) {
    int own;
    char* name = ts_PopString(a, b, &own);
    ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    void* o = fn_801E18B4(new Mem44, name, F(int, F(char*, self, 0x80), 0xc));
    if (own && name) delete[] name;
    ts_PushInt(a, b, (int)o);
}
