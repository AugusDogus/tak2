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
extern GP(Pads) gInput;
extern GP(char) gWorld;              // game globals
int fn_8003CD38(int);                   // player active?
}
extern "C" {
int fn_8003D4A0(int);
int fn_8006A5AC(void*);
}

// Join: a player without a pad takes the first free connected pad that pressed start (+0x68)
// alone; a player with a pad is handled by fn_8003D4A0.
extern "C" int fn_8003D2E8(int player) {
    if (!fn_8003CD38(player)) return 0;
    if (gInput->HasPad(player)) return fn_8003D4A0(player);
    for (unsigned i = 0; i < gInput->Count(); i++) {
        if (gInput->InUse(i)) continue;
        Device* d = gInput->Get(i);
        if (!d->Connected()) continue;
        if (Pressed(d, 0x68) && !Pressed(d, 0x30) && !Pressed(d, 0x40)) {
            gInput->Assign(player, i);
            fn_8006A5AC(gWorld);
            return 1;
        }
    }
    return 0;
}
