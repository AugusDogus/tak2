#include "port/types.h"
// ppcdiff: vfill=0 vstk=0
#define F(T, p, off) PORT_F(T, p, off)
extern "C" {
void fn_802D2124(void*, int);            // sprite destructor
void fn_802D6D6C(void*, int);            // text widget destructor
void fn_802D9C94(void* p, int a);        // list widget destructor
}
// Member layout, so that g++ itself generates the member destruction (the item array is destroyed element by
// element through the vtable).
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Item : WBase { char rest[0x540 - 0x19c]; };
struct MSprite { char d[0x19c]; ~MSprite() { fn_802D2124(this, 2); } };
struct MText { char d[0x1ec]; ~MText() { fn_802D6D6C(this, 2); } };
struct MList { char d[0x2d70]; ~MList() { fn_802D9C94(this, 2); } };
struct Grp { MSprite s; Item items[12]; };
struct Screen {
    char base[0x19c];
    Grp g;
    char pad[4];
    MList list;
    MSprite s6fac;
    MSprite s7148;
    MSprite s72e4;
    MSprite s7480;
    MSprite s761c;
    MSprite s77b8;
    MSprite s7954;
    MSprite s7af0;
    MSprite s7c8c;
    MSprite s7e28;
    MSprite s7fc4;
    MSprite s8160;
    MSprite s82fc;
    MSprite s8498;
    MSprite s8634;
    MSprite s87d0;
    MText t896c;
    MText t8b58;
    MText t8d44;
    MText t8f30;
    MText t911c;
    MText t9308;
    MText t94f4;
    MText t96e0;
    MText t98cc;
    MText t9ab8;
    MText t9ca4;
    ~Screen() {}
};
// Destructor of a HUD screen (a sprite-derived object): eleven texts, sixteen sprites, the list widget, twelve
// items and the backing sprite are destroyed in reverse order, then the sprite base with the caller's flags.
extern "C" void fn_80181060(Screen* w, int flags)
{
    w->~Screen();
    fn_802D2124(w, flags);
}
