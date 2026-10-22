#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
static inline int Pressed(void* s, int off) {
    int r = 0;
    if (!F(int, s, off)) r = F(int, s, off + 4) == 1;
    return r;
}
struct Device {
    char pad[0xe8];
    virtual void d0();
    virtual void d1();
    virtual void d2();
    virtual int Connected();        // vtable +0x20
};
struct Pads {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void Assign(int player, int pad);   // vtable +0x28
    virtual void v5();
    virtual int HasPad(int player);             // vtable +0x38
    virtual int InUse(int pad);                 // vtable +0x40
    virtual void v8();
    virtual unsigned Count();                   // vtable +0x50
    virtual char* State(int player);            // vtable +0x58
    virtual Device* Get(int pad);               // vtable +0x60
};
extern "C" {
extern GP(Pads) lbl_804055C4;
extern GP(char) lbl_80404F64;              // game globals
int fn_8003CD38(int);                   // player active?
}

// The player pressed button +0x70: 1 if the flag at +0x6cf34 of the menu was clear, else it
// is cleared now (0).
extern "C" int fn_8003D5C8(int player) {
    if (fn_8003CD38(player)) {
        char* s = lbl_804055C4->State(player);
        if (Pressed(s, 0x70)) {
            char* m = F(char*, lbl_80404F64, 0x388c);
            if (!F(int, m, 0x6cf34)) return 1;
            F(int, m, 0x6cf34) = 0;
        }
    }
    return 0;
}
