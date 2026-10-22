#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void* fn_801BB8D8(int);                 // new

void* fn_800F3078(void*);   // ctor
}
struct Track {
    char pad[0x14];
    virtual void v0();
    virtual void Start();   // +0x10
};

// Script: push a new started 0x18-byte track (fn_800F3078).
extern "C" void fn_8001EADC(char* a, void* b) {
    Track* t = (Track*)fn_800F3078(fn_801BB8D8(0x18));
    t->Start();
    fn_802AB564(a, b, (int)t);
}
