#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern GP(char) lbl_80404F64;              // game globals (+0x3dc players, +0x3e4 count)
extern GP(char) lbl_8040572C;              // camera
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
char* fn_801D5FBC(void*, void*, int);   // script object argument
void fn_80066AC8(void*, int);
extern F32 lbl_80346788[];
char* fn_8021467C(void*, int);
float fn_800FA5F0(void*);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return 0u < F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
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

// Script: fn_800FA5F0(camera mode 0xa) if that mode is current, else a default.
extern "C" void fn_800184BC(char* a, void* b) {
    float f = lbl_80346788[0];
    char* ctl = lbl_8040572C + 0x70;
    char* c = fn_8021467C(ctl, 0xa);
    if (ModeId(F(CamMode*, ctl, 0x10)) == 0xa) f = fn_800FA5F0(c);
    fn_802AB5A4(a, b, f);
}
