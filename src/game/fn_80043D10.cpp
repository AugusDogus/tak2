#include "port/types.h"
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92500000,0x9254665c=0x92600000,0x92546654=0x92510000
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92510000,0x92556654=0x92500000,0x92546654=0,0x9254665c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0x92510000,0x92556654=0x92520000,0x92566654=0,0x9254665c=0
// ppcdiff-run: PPC_ARGS=a1=0x92500000 PPC_POKE=0x80404E9C=0
struct Screen;
extern "C" {
extern char lbl_803715E8[];             // vtable
extern GP(Screen) lbl_80404E9C;         // list of extras screens
void fn_801BC4C0(void*);                // free
void fn_800443C8(void*);
void fn_802D2124(void*, int);           // sprite destructor
void fn_802D6D6C(void*, int);           // text destructor
void fn_802CE3F8(void*, int);           // panel destructor
void fn_802CD700(void*, int);           // list destructor
}
// Member layout, so that g++ itself generates the member destruction (the widget arrays are
// destroyed element by element through the vtable).
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Item : WBase { char rest[0x540 - 0x19c]; };
struct MSprite { char d[0x19c]; ~MSprite() { fn_802D2124(this, 2); } };
struct MText { char d[0x1ec]; ~MText() { fn_802D6D6C(this, 2); } };
struct MPanel { char d[0xab0c]; ~MPanel() { fn_802CE3F8(this, 2); } };
struct MList { char d[0x5c80]; ~MList() { fn_802CD700(this, 2); } };
struct Group { MSprite s; char pad[0x10]; MSprite s2; MText text; ~Group() {} };
struct Items { MSprite s; Item items[12]; ~Items() {} };
struct Menu {
    MList list;
    MText title;                        // +0x5c80
    Group group;                        // +0x5e6c
    char pad2[0xc];
};
struct Page {
    MPanel p0;
    MText tab0c;
    MPanel pacf8;
    MPanel p15804;
    Items items;                        // +0x20310
    char pad[4];
    ~Page() {}
};
struct Screen {
    char base[0x198];
    GP(char) vt;
    Menu m19c;
    Menu m6548;
    MPanel pc8f4;
    Page page;                          // +0x17400
    MPanel p3b7b0;
    MText t462bc;
    MSprite s464a8;
    char pad[0x10];
    GP(Screen) next;                    // +0x46654
    S32 f658;
    GP(void) buf;                       // +0x4665c
    ~Screen() {
        vt = lbl_803715E8;
        if (buf) fn_801BC4C0(buf);
        buf = 0;
        if (lbl_80404E9C == this) {
            lbl_80404E9C = next;
        } else {
            for (Screen* n = lbl_80404E9C; n && n->next; n = n->next)
                if (n->next == this) n->next = next;
        }
        fn_800443C8(this);
    }
};

// Extras screen destructor: free its buffer, unlink from the screen list, then destroy the
// members and the base sprite.
extern "C" void fn_80043D10(Screen* w, int flags) {
    w->~Screen();
    fn_802D2124(w, flags);
}
