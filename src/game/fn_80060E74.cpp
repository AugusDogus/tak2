#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_8036FAE0[];   // vtable
void fn_80061088(void*);
void fn_802D6D6C(void*, int);   // text dtor
void fn_802D2124(void*, int);   // sprite dtor
}
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Spr : WBase { };
struct MText { char d[0x1ec]; ~MText() { fn_802D6D6C(this, 2); } };
struct MSprite { char d[0x19c]; ~MSprite() { fn_802D2124(this, 2); } };
struct Page {
    char base[0x1c8];
    MSprite m1c8;
    MText m364;
    MSprite m550;
    MText m6ec;
    MSprite m8d8;
    MText ma74;
    MSprite mc60;
    MText mdfc;
    MSprite mfe8;
    MText m1184;
    MSprite m1370;
    MText m150c;
    MText m16f8;
    MText m18e4;
    MText m1ad0;
    MText m1cbc;
    MSprite m1ea8;
    MText m2044;
    MSprite m2230;
    MText m23cc;
    MSprite m25b8;
    MText m2754;
    Spr row[4];
    MSprite m2fb0;
    MSprite m314c;
    MSprite m32e8;
    MSprite m3484;
    MSprite m3620;
    MSprite m37bc;
    MSprite m3958;
    MSprite m3af4;
    MText m3c90;
    char pad0[0xc];
    MSprite m3e88;
    MText m4024;
    ~Page() {
        F(char*, this, 0x198) = lbl_8036FAE0;
        fn_80061088(this);
    }
};

// Destructor of the HUD page (members, then the sprite base).
extern "C" void fn_80060E74(Page* p, int flag)
{
    p->~Page();
    fn_802D2124(p, flag);
}
