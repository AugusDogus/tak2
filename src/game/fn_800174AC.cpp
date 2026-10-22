#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct CamMode {
    char pad[0xc];
    virtual void Id_pad0();
    virtual void Id_pad1();
    virtual void Id_pad2();
    virtual void Id_pad3();
    virtual int Id();                    // vtable +0x28
};
static inline int ModeId(CamMode* m) {
    int id;
    if (!m) id = 0;
    else id = m->Id();
    return id;
}
extern "C" {
extern GP(char) lbl_8040572C;              // camera
float fn_802AB6B8(void*, void*);
}

// Script (f): set the current camera mode's +0x10 float when that mode is 0xb.
extern "C" void fn_800174AC(char* a, void* b) {
    float f = fn_802AB6B8(a, b);
    char* cam = lbl_8040572C;
    if (ModeId(F(CamMode*, cam, 0x80)) == 0xb) F(float, F(char*, cam, 0x80), 0x10) = f;
}
