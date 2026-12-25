#include "port/types.h"
struct Screen;
extern "C" {
extern char lbl_803715E8[];             // vtable
extern GP(Screen) lbl_80404E9C;         // list of extras screens
void Task__Kill(void*);                // free
void fn_800443C8(void*);
void CMenuItem_dtor(void*, int);           // sprite destructor
void CTextItem_dtor(void*, int);           // text destructor
void fn_802CE3F8(void*, int);           // panel destructor
void fn_802CD700(void*, int);           // list destructor
}
// Member layout, so that g++ itself generates the member destruction (the widget arrays are
// destroyed element by element through the vtable).
struct WBase { char d[0x198]; virtual ~WBase(); };
struct Item : WBase { char rest[0x540 - 0x19c]; };
struct MSprite { char d[0x19c]; ~MSprite() { CMenuItem_dtor(this, 2); } };
struct MText { char d[0x1ec]; ~MText() { CTextItem_dtor(this, 2); } };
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
        if (buf) Task__Kill(buf);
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
    CMenuItem_dtor(w, flags);
}
