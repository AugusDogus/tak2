#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Pair { S32 a, b; };
struct Menu {
    char base[0x198]; GP(char) vt;      // sprite
    char list[0x63ac];                  // +0x19c
    char body[0x63ac];                  // +0x6548
    char panel[0xab0c];                 // +0xc8f4
    char page[0x243b0];                 // +0x17400
    char panel2[0xab0c];                // +0x3b7b0
    char text[0x1ec];                   // +0x462bc
    char icon[0x1ac];                   // +0x464a8
    GP(Menu) next;                      // +0x46654
    S32 f658, f65c;
    Pair action;                        // +0x46660
};
extern "C" {
extern char lbl_803715E8[];             // vtable
extern Pair lbl_8034D08C[];             // default
extern GP(Menu) lbl_80404E9C;              // list of extras screens
void* CMenuItem_ctor(void*);                // sprite constructor
void* fn_802D04E0(void*);
void* fn_802CE2C4(void*);                // panel constructor
char* fn_80043508(void*);               // extras page constructor
void* CTextItem_ctor(void*);                // text constructor
void CMenuItem_AddChild(void*, void*);         // attach child
}

// Extras screen constructor: builds its widgets, appends itself to the screen list.
extern "C" Menu* fn_80043BDC(Menu* p) {
    CMenuItem_ctor(p);
    p->vt = lbl_803715E8;
    fn_802D04E0(p->list);
    fn_802D04E0(p->body);
    fn_802CE2C4(p->panel);
    fn_80043508(p->page);
    fn_802CE2C4(p->panel2);
    CTextItem_ctor(p->text);
    CMenuItem_ctor(p->icon);
    p->action = lbl_8034D08C[0];
    p->f65c = 0;
    p->next = 0;
    p->f658 = 0;
    if (!lbl_80404E9C) {
        lbl_80404E9C = p;
    } else {
        Menu* n = lbl_80404E9C;
        while (n->next) n = n->next;
        n->next = p;
    }
    CMenuItem_AddChild(p, p->body);
    CMenuItem_AddChild(p, p->list);
    CMenuItem_AddChild(p, p->text);
    CMenuItem_AddChild(p, p->panel);
    CMenuItem_AddChild(p, p->page);
    CMenuItem_AddChild(p, p->panel2);
    return p;
}
