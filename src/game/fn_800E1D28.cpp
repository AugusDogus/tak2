// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_VRET=1
// ppcdiff-run: PPC_VRET=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x28f8=0,a1+0x2acc=0,a1+0x2afc=0,a1+0x2b00=0,a1+0x2b40=0,a1+0x2910=0,a1+0x2914=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x2acc=1,0x8040594C=0,a1+0x2b40=0x92100000,0x92100014=0x92200000,0x92200014=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x2acc=1,0x8040594C=0x92300000,a1+0x2b40=0x92100000,0x92100014=0
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_80367808[], lbl_803677E8[], lbl_80367718[], lbl_803678C8[];   // vtables of this class
extern char lbl_80379690[], lbl_80379750[];     // vtables of the base class
extern char lbl_803D5340[];              // message hub
extern char* lbl_8040594C;
void fn_80086274(char* v, int flags);
void fn_800E85F0(char*, int);
void fn_800EA37C(char*, int);
void fn_801B2934(char*, int);
void fn_801BAC74(void*);                 // free
void fn_801CA458(char*, int);
void fn_801CA60C(void* set, void* node);
void fn_801E18E4(void* p, int v);
void fn_801FCF3C(void* p, int v);
void fn_8025013C(char*, int);            // base destructor
void fn_80264AB4(void*, void*);
void fn_802E8364(void* g, void* h);
}
struct Owner { char pad[0x48]; VS1(a) virtual int Kind(); };
struct Item { char pad[0x50]; VS2(a) virtual void Drop(char* from, Item* self); };
// Destructor of a big game object (o): its vtables are set, the helper +0x28f8 deleted, its listener +0x348
// removed from the message hub, every held item (106 slots at +0x290c) whose owner is of kind 1 is dropped, the
// registrations +0x2acc/+0x2afc/+0x2b00 released, the list +0x2b40 freed, then the members are destroyed (inventory
// +0x2908, the 2 x 2 nested array at +0x5c0, +0x438, +0x364, +0x348, +0x190) and the base destructor runs.
extern "C" void fn_800E1D28(char* o, int flags)
{
    F(GP(char), o, 0x190) = lbl_80367808;
    F(GP(char), o, 0x360) = lbl_803677E8;
    F(GP(char), o, 0x404) = lbl_80367718;
    F(GP(char), o, 0x30) = lbl_803678C8;
    if (F(GP(void), o, 0x28f8) != 0) {
        fn_801E18E4(F(GP(void), o, 0x28f8), 3);
        F(GP(void), o, 0x28f8) = 0;
    }
    fn_801CA60C(lbl_803D5340, o + 0x348);
    for (U32 i = 0; i < 0x6a; i++) {
        Item* it = 0;
        if (i <= 0x69) it = F(GP(Item), o, 0x290c + i * 4);
        if (it != 0 && F(GP(Owner), it, 0)->Kind() == 1) it->Drop(o, it);
    }
    if (F(S32, o, 0x2acc) != 0 && lbl_8040594C != 0) fn_802E8364(lbl_8040594C, o + 0x2acc);
    if (F(S32, o, 0x2afc) != 0) {
        fn_80264AB4(F(GP(void), o, 0x2af8), o + 0x2afc);
        F(S32, o, 0x2afc) = 0;
    }
    if (F(S32, o, 0x2b00) != 0) {
        fn_80264AB4(F(GP(void), o, 0x2af8), o + 0x2b00);
        F(S32, o, 0x2b00) = 0;
    }
    while (F(GP(char), o, 0x2b40) != 0) {
        char* n = F(GP(char), o, 0x2b40);
        char* next = F(GP(char), n, 0x14);
        fn_801BAC74(n);
        F(GP(char), o, 0x2b40) = next;
    }
    fn_80086274(o + 0x2908, 2);
    for (int e = 1; e >= 0; e--) {
        char* el = o + 0x5c0 + e * 0x1160;
        for (int k = 1; k >= 0; k--) fn_800EA37C(el + 8 + k * 0x8ac + 4, 2);
    }
    fn_800E85F0(o + 0x438, 2);
    fn_801FCF3C(o + 0x364, 0);
    fn_801CA458(o + 0x348, 0);
    F(GP(char), o, 0x190) = lbl_80379690;
    F(GP(char), o, 0x30) = lbl_80379750;
    fn_801B2934(o + 0x190, 0);
    fn_8025013C(o, flags);
}
