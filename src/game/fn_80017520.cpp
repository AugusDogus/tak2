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
void fn_802AB564(void*, void*, int);
}

// Script: the current camera mode's +0x2c word when that mode is 0xb, else 0.
extern "C" void fn_80017520(char* a, void* b) {
    char* cam = lbl_8040572C;
    int r = 0;
    if (ModeId(F(CamMode*, cam, 0x80)) == 0xb) r = F(int, F(char*, cam, 0x80), 0x2c);
    fn_802AB564(a, b, r);
}
