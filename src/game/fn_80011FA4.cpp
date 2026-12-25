#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushFloat(void*, void*, float);
void Simple__GetWeaponHitInfo(int id, void* rec, void* p2, void* p3, void* pos, void* v1, void* v2, void* p7);  // record lookup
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
extern "C" void Simple__GetWeaponDamage(char* a, void* b) {
    Rec* rec;
    Simple__GetWeaponHitInfo(ts_PopInt(a, b), &rec, 0, 0, 0, 0, 0, 0);
    ts_PushFloat(a, b, rec->Value());
}
