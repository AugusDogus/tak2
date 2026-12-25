#include "port/types.h"
extern "C" {
extern char lbl_80386240[];
void fn_802CEA2C(void*);
void EzNode__dtor(void*, int);
void CMenuItem_dtor(void*, int);
void CTextItem_dtor(void*, int);
void fn_802CD700(void*, int);
}
struct ItemBase { char d[0x198]; virtual ~ItemBase(); };
struct Item : ItemBase { char e[0x540 - 0x19c]; };
struct Sprite { char d[0x19c]; ~Sprite() { CMenuItem_dtor(this, 2); } };
struct Text { char d[0x1ec]; ~Text() { CTextItem_dtor(this, 2); } };
struct List { char d[0x20]; ~List() { EzNode__dtor(this, 2); } };
struct ItemGroup { Sprite back; Item items[12]; S32 count; };
struct Frame {
    Sprite s0;
    Sprite s1;
    Sprite s2;
    Sprite s3;
    Sprite s4;
    char pad80c[0x10];
    Sprite s5;
    Sprite s6;
    ~Frame() {}
};
struct Menu {
    char pad[0x198];
    GP(char) vt;
    char pad19c[0x5c80 - 0x19c];
    Text title;
    ItemGroup group;
    Frame frame;
    char padaa60[0xaa70 - 0xaa60];
    List list;
    ~Menu() {
        vt = lbl_80386240;
        fn_802CEA2C(this);
    }
};
extern "C" void fn_802CE3F8(Menu* o, int a) {
    o->~Menu();
    fn_802CD700(o, a);
}
