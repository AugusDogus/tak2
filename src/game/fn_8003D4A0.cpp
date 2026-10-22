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
struct LevelInfo { char pad[0x20]; U32 flags; char pad2[0x10]; };
extern "C" {
extern LevelInfo lbl_80399440[];        // level table
extern GP(char) lbl_80404EDC;              // HUD
}

// A player with a pad pressed start (+0x68) alone: in levels with flag 0x80 it may take the
// free HUD slot. Returns 1 on such a press.
extern "C" int fn_8003D4A0(int player) {
    if (fn_8003CD38(player)) {
        char* s = lbl_804055C4->State(player);
        if (Pressed(s, 0x68) && !Pressed(s, 0x30) && !Pressed(s, 0x40)) {
            char* g = lbl_80404F64;
            if (g && (lbl_80399440[F(int, F(char*, g, 0x3a0), 0x4)].flags & 0x80)) {
                char* h = lbl_80404EDC;
                if (F(int, h, 0xf0) && F(int, h, 0xc0) == -1) F(int, h, 0xc0) = player;
            }
            return 1;
        }
    }
    return 0;
}
