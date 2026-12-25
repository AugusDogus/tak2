#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036F350[];             // vtable
void fn_80058670(void*);
int MemFree(void*);
void CMenuItem_dtor(void*, int);           // sprite dtor
void CTextItem_dtor(void*, int);           // text widget dtor
void fn_8004A2DC(void*, int);
void fn_8004C938(void*, int);
void fn_80060E74(void*, int);
void fn_802CC880(void*, int);
void fn_802CD700(void*, int);
void fn_802CE3F8(void*, int);
int fn_802C936C(void*, int);           // base screen dtor
}
// Member layout, so that g++ itself generates the member destruction (the widget arrays are
// destroyed element by element through the vtable).
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Text : WBase { char rest[0x1ec - 0x19c]; };
struct Item : WBase { char rest[0x540 - 0x19c]; };
struct MSprite { char d[0x19c]; ~MSprite() { CMenuItem_dtor(this, 2); } };
struct MText { char d[0x1ec]; ~MText() { CTextItem_dtor(this, 2); } };
struct M348 { char d[0x6a5c]; ~M348() { fn_802CC880(this, 2); } };
struct M6DA4 { char d[0xab0c]; ~M6DA4() { fn_802CE3F8(this, 2); } };
struct M118B0 { char d[0xab0c]; ~M118B0() { fn_802CE3F8(this, 2); } };
struct M1C558 { char d[0xab10]; ~M1C558() { fn_802CE3F8(this, 2); } };
struct M276E0 { char d[0x4218]; ~M276E0() { fn_80060E74(this, 2); } };
struct M31CA4 { char d[0x1a1e8]; ~M31CA4() { fn_8004A2DC(this, 2); } };
struct M4BE8C { char d[0x1609c]; ~M4BE8C() { fn_8004C938(this, 2); } };
struct M61F28 { char d[0xab0c]; ~M61F28() { fn_802CE3F8(this, 2); } };
struct M757D8 { char d[0xab0c]; ~M757D8() { fn_802CE3F8(this, 2); } };
struct M802E4 { char d[0x100]; ~M802E4() { fn_802CE3F8(this, 2); } };
struct Panel { char d[0x5c80]; ~Panel() { fn_802CD700(this, 2); } };
struct PanelX : Panel { Text texts[8]; Item items[4]; };
struct Grp { MSprite s; char pad[0x10]; MSprite s2; MText t; };
struct PanelY : Panel { MText t; };
struct Screen {
    char base[0x1ac];
    MSprite s1ac;
    M348 m348;
    M6DA4 m6da4;
    M118B0 m118b0;
    MSprite s1c3bc;
    M1C558 m1c558;
    MSprite s27068;
    MSprite s27204;
    MSprite s273a0;
    char pad0[0x4];
    MSprite s27540;
    char pad1[0x4];
    M276E0 m276e0;
    PanelY p2b8f8;
    Grp g31764;
    char pad3[0xc];
    M31CA4 m31ca4;
    M4BE8C m4be8c;
    M61F28 m61f28;
    MSprite s6ca34;
    MSprite s6cbd0;
    MSprite s6cd6c;
    char pad4[0x30];
    MText t6cf38;
    MText t6d124;
    MText t6d310;
    MText t6d4fc;
    PanelX px;
    GP(void) buf;
    char pad5[0xc];
    M757D8 m757d8;
    M802E4 m802e4;
    ~Screen() {
        F(char*, this, 0x198) = lbl_8036F350;
        fn_80058670(this);
        if (buf) MemFree(buf);
    }
};

// Screen destructor (members, then the base).
extern "C" void fn_80058400(Screen* w, int flag) {
    w->~Screen();
    fn_802C936C(w, flag);
}
