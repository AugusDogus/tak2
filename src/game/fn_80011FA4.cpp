#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int fn_802AB650(void*, void*);
void fn_802AB5A4(void*, void*, float);
void fn_80207CA4(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
}
struct Rec {
    char pad[0x50];
    virtual void Value_pad0();
    virtual void Value_pad1();
    virtual void Value_pad2();
    virtual void Value_pad3();
    virtual float Value();               // vtable +0x28
};

// Script (id): record id's value (virtual).
extern "C" void fn_80011FA4(char* a, void* b) {
    Rec* rec;
    fn_80207CA4(fn_802AB650(a, b), &rec, 0, 0, 0, 0, 0, 0);
    fn_802AB5A4(a, b, rec->Value());
}
