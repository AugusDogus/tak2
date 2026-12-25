#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036F760[];             // vtable
void fn_802C788C(void*, int);
void CTextItem_dtor(void*, int);           // text widget dtor
void DebugMenu__dtor(void*, int);
void fn_802D60A4(void*, int);
int fn_802C936C(void*, int);           // base screen dtor
}
// Member layout, so that g++ itself generates the member destruction (the widget arrays are
// destroyed element by element through the vtable).
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Text : WBase { char rest[0x1ec - 0x19c]; };
struct Sprite : WBase { };
struct M19C { char d[0x41d8 - 0x19c]; ~M19C() { fn_802C788C(this, 2); } };
struct MText { char d[0x1ec]; ~MText() { CTextItem_dtor(this, 2); } };
struct M479C { char d[0x4c40 - 0x479c]; ~M479C() { DebugMenu__dtor(this, 2); } };
struct M6B14 { char d[0x8114 - 0x6b14]; ~M6B14() { fn_802D60A4(this, 2); } };
struct Screen {
    char base[0x19c];
    M19C m19c;
    MText t41d8, t43c4, t45b0;
    M479C m479c;
    MText t4c40, t4e2c;
    Text texts6[6];
    Text texts8[8];
    char pad0[0x6b14 - 0x6b00];
    M6B14 m6b14;
    Sprite spr0[4];
    char pad1[4];
    Sprite spr1[4];
    char pad2[4];
    Sprite spr2[4];
    char pad3[4];
    Sprite spr3[4];
    ~Screen() { F(char*, this, 0x198) = lbl_8036F760; }
};

// Screen destructor (members, then the base).
extern "C" void fn_80058C80(Screen* w, int flag) {
    w->~Screen();
    fn_802C936C(w, flag);
}
