// ppcdiff: vfill=0 vstk=0
// ppcdiff-run: PPC_VRET=1
// ppcdiff-run: PPC_VRET=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x28f8=0,a1+0x2acc=0,a1+0x2afc=0,a1+0x2b00=0,a1+0x2b40=0,a1+0x2910=0,a1+0x2914=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x2acc=1,0x8040594C=0,a1+0x2b40=0x92100000,0x92100014=0x92200000,0x92200014=0
// ppcdiff-run: PPC_VRET=1 PPC_POKE=a1+0x2acc=1,0x8040594C=0x92300000,a1+0x2b40=0x92100000,0x92100014=0
#include "port/types.h"
#include "game/vtab.h"
struct Kart;
extern "C" {
extern char lbl_80367808[], lbl_803677E8[], lbl_80367718[], lbl_803678C8[];   // vtables of this class
extern char lbl_80379690[], lbl_80379750[];     // vtables of the base class
extern char lbl_803D5340[];              // message hub
extern GP(char) lbl_8040594C;
void fn_80086274(void* v, int flags);
void fn_800E85F0(void*, int);
int fn_800EA37C(void*, int);
void fn_801B2934(void*, int);
int fn_801BAC74(void*);                 // free
void fn_801CA458(void*, int);
int fn_801CA60C(void* set, void* node);
void fn_801E18E4(void* p, int v);
void fn_801FCF3C(void* p, int v);
void fn_8025013C(void*, int);            // base destructor
int fn_80264AB4(void*, void*);
int fn_802E8364(void* g, void* h);
}
struct Owner { char pad[0x48]; VS1(a) virtual int Kind(); };
struct Item { char pad[0x50]; VS2(a) virtual void Drop(Kart* from, Item* self); };
struct Second { GP(char) vt; char p4[0x1b4]; ~Second() { fn_801B2934(this, 0); } };
struct Actor {                           // base object with a second vtable at +0x190
    char p0[0x30];
    GP(char) vt;                         // 0x30
    char p34[0x190 - 0x34];
    Second second;                       // 0x190
    ~Actor() { second.vt = lbl_80379690; vt = lbl_80379750; }
};
struct Listener { char p0[0x18]; GP(char) vt; ~Listener() { fn_801CA458(this, 0); } };
struct Path { char p0[0xa0]; GP(char) vt; ~Path() { fn_801FCF3C(this, 0); } };
struct Shared { char p0[0x188]; ~Shared() { fn_800E85F0(this, 2); } };
struct View { char p0[0x8a8]; ~View() { fn_800EA37C(this, 2); } };
struct Wheel { S32 f0; View view; };
struct Axle { char p0[8]; Wheel wheel[2]; };
struct Contact { char p0[0x3c]; };
struct Inventory {
    GP(char) owner; GP(Item) items[0x6a]; S32 cur;
    Item* Get(unsigned i) { if (i > 0x69) return 0; return items[i]; }
    unsigned Num() const { return 0x6a; }
    ~Inventory() { fn_80086274(this, 2); }
};
struct Node { char p0[0x14]; GP(Node) next; };
struct Kart : Actor, Listener, Path {
    Listener* GetListener() { return this; }
    char p408[0x434 - 0x408];
    S32 f434;
    Shared shared;                       // 0x438
    Axle axle[2];                        // 0x5c0
    Contact contact[2];                  // 0x2880
    GP(char) helper;                     // 0x28f8
    char p28fc[0x2908 - 0x28fc];
    Inventory inv;                       // 0x2908
    char p2ab8[0x2acc - 0x2ab8];
    GP(char) shadow;                     // 0x2acc
    char p2ad0[0x2af8 - 0x2ad0];
    GP(char) world;                      // 0x2af8
    S32 reg1, reg2;                      // 0x2afc
    char p2b04[0x2b40 - 0x2b04];
    GP(Node) list;                       // 0x2b40
    ~Kart()
    {
        second.vt = lbl_80367808;
        Listener::vt = lbl_803677E8;
        Path::vt = lbl_80367718;
        Actor::vt = lbl_803678C8;
        if (helper) {
            fn_801E18E4(helper, 3);
            helper = 0;
        }
        fn_801CA60C(lbl_803D5340, GetListener());
        for (unsigned i = 0; i < inv.Num(); i++) {
            Item* it = inv.Get(i);
            if (it && PORT_F(GP(Owner), it, 0)->Kind() == 1) it->Drop(this, it);
        }
        if (shadow && lbl_8040594C) fn_802E8364(lbl_8040594C, &shadow);
        if (reg1) {
            fn_80264AB4(world, &reg1);
            reg1 = 0;
        }
        if (reg2) {
            fn_80264AB4(world, &reg2);
            reg2 = 0;
        }
        while (list) {
            Node* next = list->next;
            fn_801BAC74(list);
            list = next;
        }
    }
};
// Destructor of a big game object (o): its vtables are set, the helper +0x28f8 deleted, its listener +0x348
// removed from the message hub, every held item (106 slots at +0x290c) whose owner is of kind 1 is dropped, the
// registrations +0x2acc/+0x2afc/+0x2b00 released, the list +0x2b40 freed, then the members are destroyed (inventory
// +0x2908, the 2 x 2 nested array at +0x5c0, +0x438, +0x364, +0x348, +0x190) and the base destructor runs.
extern "C" void fn_800E1D28(Kart* o, int flags)
{
    o->~Kart();
    fn_8025013C(o, flags);
}
