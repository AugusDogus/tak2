#include "port/types.h"
#ifdef TAK2_HOST
#include <new>
#else
inline void* operator new(unsigned, void* p) { return p; }
#endif
// Set of flag bits.
struct Flags {
    U32 bits;
    Flags(U32 b) : bits(b) {}
    Flags(const Flags& o) : bits(o.bits) {}
    Flags operator|(const Flags& o) const { Flags r(*this); r.bits |= o.bits; return r; }
    Flags operator~() const { Flags r(~bits); return r; }
    void Set(U32 b) { bits = b; }
    // The setters return the object, and the initialiser assigns it to itself: the original constructs the
    // result of an operator in place and then copies it, which makes the compiler reload the other flags.
    Flags& SetOr(const Flags& a, const Flags& b) { Flags r(a); r.bits |= b.bits; bits = r.bits; return *this; }
    Flags& SetNot(const Flags& a) { Flags r(~a.bits); bits = r.bits; return *this; }
};
// Node of a tree of bit-packed identifiers: a parent hands out the bits under its own to its children.
struct Op {
    U32 value;   // bits of this node and its parents
    U32 mask;    // which bits identify this node
    U32 field;   // bits that number the children
    S32 shift;   // position of the child number
    static U32 Bits(int last)
    {
        U32 b = 0;
        for (int n = last; n > 0; n >>= 1) b++;
        return b;
    }
    static U32 Low(U32 n)
    {
        U32 m = 0;
        for (U32 i = 0; i < n; i++) m = (m << 1) | 1;
        return m;
    }
    Op(int last)
    {
        U32 b = Bits(last);
        shift = 32 - b;
        value = 0;
        mask = 0;
        field = Low(b) << shift;
    }
    void Child(Op& self, int id, int last = 0) const
    {
        U32 b = Bits(last);
        self.value = value | (id << shift);
        self.mask = mask | field;
        self.shift = shift - b;
        self.field = Low(b) << self.shift;
    }
};
struct Vec3f { F32 x, y, z; Vec3f() {} Vec3f(float ax, float ay, float az) { x = ax; y = ay; z = az; } };
struct Ring {
    GP(GP(void)) data;
    S32 count;
    S32 cap;
    S32 grow;
    S32 clear;
    S32 f14;
    Ring(int c, int g)
    {
        data = PORT_NEW_ARR(GP(void), c);
        count = 0;
        cap = c;
        grow = g;
        clear = 0;
        f14 = 0;
    }
    ~Ring() { if (data) PORT_DELETE(data); }
};
struct Zero6 { S32 a, b, c, d, e, f; Zero6() { a = 0; b = 0; c = 0; d = 0; e = 0; f = 0; } };
struct Zero2 { S32 a, b; Zero2() { a = 0; b = 0; } };
struct System { char pad[0x54bc]; };
struct Actor { char pad[0x224]; };
struct Actor2 { char pad[0x224]; };
extern "C" {
extern Zero6 lbl_803BF7B8[2];
extern Zero2 lbl_803BF7E8[2];
extern System gGameMgrStatic;
extern Actor lbl_803C4CB4[4];
extern Actor2 lbl_803C57EC[2];
extern Op kClass_Root, lbl_803C5C5C, kClass_40000000, lbl_803C5C7C, kClass_Actor, kClass_64000000, kClass_68000000,
    lbl_803C5CBC, lbl_803C5CCC, lbl_803C5CDC, lbl_803C5CEC, kClass_Protagonist, lbl_803C5D0C, kClass_Simple,
    kClass_Floater, lbl_803C5D3C, kClass_Mover, kClass_Avatar, lbl_803C5D6C, lbl_803C5D7C, kClass_Catapult,
    kClass_Missile, lbl_803C5DAC, lbl_803C5DBC, lbl_803C5DCC, lbl_803C5DDC, lbl_803C5DEC, lbl_803C5DFC,
    lbl_803C5E0C, lbl_803C5E1C, lbl_803C5E2C, kClass_Fighter, lbl_803C5E4C, kClass_Pickup, lbl_803C5E6C,
    lbl_803C5E7C, kClass_Enemy, lbl_803C5E9C;
extern Vec3f lbl_803C5EAC[4];
extern Ring lbl_803C605C, lbl_803C6080, lbl_803C6098;
extern Vec3f lbl_803C63D0, lbl_803C63DC, lbl_803C63E8, lbl_803C63F4;
extern Flags kLayerNone, lbl_80405BC0, lbl_80405BC4, kLayer20000000, kLayer10000000, lbl_80405BD0, lbl_80405BD4, lbl_80405BD8,
    lbl_80405BDC, lbl_80405BE0, kLayer00400000, lbl_80405BE8, kLayerAll, kLayer1FBFFFFF, kLayerC0000000, lbl_80405BF8,
    lbl_80405BFC, lbl_80405C00, lbl_80405C04, lbl_80405C08, lbl_80405C0C, lbl_80405C10, lbl_80405C14, lbl_80405C18,
    lbl_80405C1C, lbl_80405C20, lbl_80405C24, lbl_80405C28;
extern U32 lbl_80405C2C;
extern U32 lbl_8040516C, lbl_80405170, lbl_80405174, lbl_80405178, lbl_8040517C, lbl_80405180;
int CGameMgr_ctor(System*);
void fn_80052D04(System*, int);
int fn_80053F78(Actor*);
int fn_8011A688(Actor2*);
void fn_8011A6FC(Actor2*, int);
}
// Static initialisation (init != 0) / destruction (init == 0) of this TU's globals, priority 0xffff.
extern "C" void StaticInit_GameMgrAndLayers(int init, int prio)
{
    if (prio != 0xffff) return;
    if (init) {
        {
            Zero6* p = lbl_803BF7B8;
            int i = 1;
            do { new (p) Zero6; p++; } while (i-- != 0);
        }
        {
            Zero2* p = lbl_803BF7E8;
            int i = 1;
            do { new (p) Zero2; p++; } while (i-- != 0);
        }
        CGameMgr_ctor(&gGameMgrStatic);
        {
            Actor* p = lbl_803C4CB4;
            int i = 3;
            do { fn_80053F78(p); p++; } while (i-- != 0);
        }
        {
            int i = 3;   // four objects with an empty constructor
            do { } while (i-- != 0);
        }
        {
            Actor2* p = lbl_803C57EC;
            int i = 1;
            do { fn_8011A688(p); p++; } while (i-- != 0);
        }
        kLayerNone.Set(0);
        lbl_80405BC0.Set(0x80000000);
        lbl_80405BC4.Set(0x40000000);
        kLayer20000000.Set(0x20000000);
        kLayer10000000.Set(0x10000000);
        lbl_80405BD0.Set(0x8000000);
        lbl_80405BD4.Set(0x4000000);
        lbl_80405BD8.Set(0x2000000);
        lbl_80405BDC.Set(0x1000000);
        lbl_80405BE0.Set(0x800000);
        kLayer00400000.Set(0x400000);
        lbl_80405BE8.Set(0x200000);
        kLayerAll = kLayerAll.SetNot(kLayerNone);
        kLayer1FBFFFFF = kLayer1FBFFFFF.SetNot(lbl_80405BC0 | lbl_80405BC4 | kLayer20000000 | kLayer00400000);
        kLayerC0000000 = kLayerC0000000.SetOr(lbl_80405BC0, lbl_80405BC4);
        lbl_80405BF8.Set(1);
        lbl_80405BFC.Set(2);
        lbl_80405C00.Set(4);
        lbl_80405C04.Set(8);
        lbl_80405C08.Set(0x10);
        lbl_80405C0C.Set(0x20);
        lbl_80405C10.Set(0x40);
        lbl_80405C14.Set(0x80);
        lbl_80405C18.Set(0x200);
        lbl_80405C1C.Set(0x400);
        lbl_80405C20.Set(0x800);
        lbl_80405C24.Set(0x1000);
        lbl_80405C28 = lbl_80405C28.SetOr(lbl_80405BD0, lbl_80405BD8);
        new (&kClass_Root) Op(4);
        kClass_Root.Child(lbl_803C5C5C, 1);
        kClass_Root.Child(kClass_40000000, 2);
        kClass_Root.Child(lbl_803C5C7C, 3, 6);
        kClass_Root.Child(kClass_Actor, 4, 1);
        lbl_803C5C7C.Child(kClass_64000000, 1);
        lbl_803C5C7C.Child(kClass_68000000, 2);
        lbl_803C5C7C.Child(lbl_803C5CBC, 3);
        lbl_803C5C7C.Child(lbl_803C5CCC, 4);
        lbl_803C5C7C.Child(lbl_803C5CDC, 5);
        lbl_803C5C7C.Child(lbl_803C5CEC, 6);
        kClass_Actor.Child(kClass_Protagonist, 1, 3);
        kClass_Protagonist.Child(lbl_803C5D0C, 1, 3);
        kClass_Protagonist.Child(kClass_Simple, 2, 8);
        kClass_Simple.Child(kClass_Floater, 1, 5);
        kClass_Simple.Child(lbl_803C5D3C, 2);
        kClass_Floater.Child(kClass_Mover, 1, 5);
        kClass_Protagonist.Child(kClass_Avatar, 3);
        lbl_803C5D0C.Child(lbl_803C5D6C, 1);
        lbl_803C5D0C.Child(lbl_803C5D7C, 2, 1);
        lbl_803C5D0C.Child(kClass_Catapult, 3);
        lbl_803C5D7C.Child(kClass_Missile, 1);
        kClass_Simple.Child(lbl_803C5DAC, 3);
        kClass_Simple.Child(lbl_803C5DBC, 4);
        kClass_Simple.Child(lbl_803C5DCC, 5);
        kClass_Simple.Child(lbl_803C5DDC, 6);
        kClass_Simple.Child(lbl_803C5DEC, 8);
        kClass_Floater.Child(lbl_803C5DFC, 2);
        kClass_Floater.Child(lbl_803C5E0C, 3);
        kClass_Floater.Child(lbl_803C5E1C, 4);
        kClass_Floater.Child(lbl_803C5E2C, 5);
        kClass_Mover.Child(kClass_Fighter, 1, 2);
        kClass_Mover.Child(lbl_803C5E4C, 2);
        kClass_Mover.Child(kClass_Pickup, 3);
        kClass_Mover.Child(lbl_803C5E6C, 4);
        kClass_Mover.Child(lbl_803C5E7C, 5);
        kClass_Fighter.Child(kClass_Enemy, 1);
        kClass_Fighter.Child(lbl_803C5E9C, 2);
        {
            Vec3f* v = lbl_803C5EAC;
            new (v) Vec3f(2.0f, 3.0f, 2.0f); v++;
            new (v) Vec3f(1.7f, 2.2f, 1.7f); v++;
            new (v) Vec3f(1.0f, 1.0f, 1.0f); v++;
            new (v) Vec3f(1.0f, 1.0f, 1.0f);
        }
        new (&lbl_803C605C) Ring(8, 8);
        new (&lbl_803C6080) Ring(0x20, 8);
        new (&lbl_803C6098) Ring(8, 8);
        {
            int i = 39;  // forty objects with an empty constructor
            do { } while (i-- != 0);
        }
        new (&lbl_803C63D0) Vec3f(0.0f, 0.75f, 0.0f);
        new (&lbl_803C63DC) Vec3f(-0.35f, 0.7f, 0.0f);
        new (&lbl_803C63E8) Vec3f(-0.35f, 0.7f, 0.25f);
        new (&lbl_803C63F4) Vec3f(0.2f, 0.2f, 0.2f);
        lbl_80405C2C = lbl_8040516C | lbl_80405170 | lbl_80405174 | lbl_80405178 | lbl_8040517C | lbl_80405180;
    } else {
        lbl_803C6098.~Ring();
        lbl_803C6080.~Ring();
        lbl_803C605C.~Ring();
        if (lbl_803C57EC != 0) {
            Actor2* p = lbl_803C57EC + 2;
            while (p != lbl_803C57EC) fn_8011A6FC(--p, 0);
        }
        if (lbl_803C4CB4 != 0) {
            Actor* p = lbl_803C4CB4 + 4;
            while (p != lbl_803C4CB4) --p;
        }
        fn_80052D04(&gGameMgrStatic, 2);
    }
}
