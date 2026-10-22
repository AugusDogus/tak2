#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
extern "C" {
extern char lbl_80372280[];             // vtable
void fn_802CE560(void*);
void fn_802CE3F8(void*, int);           // widget dtor
}
// Member layout, so that g++ itself generates the member destruction (the item array is
// destroyed element by element through the vtable).
struct ItemBase { char d[0x198]; virtual ~ItemBase(); };
struct Item : ItemBase { char rest[0x540 - 0x19c]; };
struct Dialog { char d[0xab0c]; ~Dialog() { fn_802CE3F8(this, 2); } };
struct Screen {
    char base[0xab0c];
    Dialog dlg;
    Item items[2];
    ~Screen() {
        F(char*, this, 0x198) = lbl_80372280;
        fn_802CE560(this);
    }
};

// Screen destructor (members, then the base).
extern "C" void fn_8004C938(Screen* w, int flag) {
    w->~Screen();
    fn_802CE3F8(w, flag);
}
