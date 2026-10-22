#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
// Objects deleted/destroyed through slot 0 of a vtable at +0, +8, +0xc, +0x18 or +0x198.
struct V0 { virtual void Dtor(int); };
struct V8 { char pad[8]; virtual void Dtor(int); };
struct VC { char pad[0xc]; virtual void Dtor(int); };
struct V18 { char pad[0x18]; virtual void Dtor(int); };
struct V198 { char pad[0x198]; virtual void Dtor(int); };
struct V10 { char pad[0x10]; virtual void v0(); virtual void Shutdown(); };
struct Node { GP(Node) prev; GP(Node) next; };
struct List { GP(Node) head; GP(Node) tail; S32 owns; S32 count; };
extern "C" {
extern char lbl_8036E668[], lbl_8036E688[], lbl_80373600[], lbl_80373740[], lbl_80345390[];   // vtables
extern char lbl_803D5328[], lbl_803D3C58[], lbl_803E0300[], lbl_803D61C4[], lbl_803D53E4[], lbl_803D617C[];
extern GP(char) lbl_80404EDC;
extern GP(char) lbl_80404F64;
extern S32 lbl_80405684;
extern GP(char) lbl_80405954;
extern GP(char) lbl_80405948;
extern GP(char) lbl_804060DC;
extern GP(char) lbl_8040596C;
extern GP(char) lbl_804056A0;
extern GP(char) lbl_80405778;
extern GP(char) lbl_804056D4;
extern GP(char) lbl_8040594C;
extern GP(char) lbl_80405950;
extern GP(char) lbl_8040572C;
extern GP(char) lbl_804056B0;
extern GP(char) lbl_80405788;
extern GP(char) lbl_80405774;
extern GP(char) lbl_80405750;
extern GP(char) lbl_80405754;
extern GP(char) lbl_80405780;
extern GP(char) lbl_8040577C;
void fn_80070E48(char*);
void fn_801BC5D8(int, int);
void fn_803091D4(void);
void fn_802F8504(void);
void fn_8028BFFC(char*);
void fn_802EE728(char*);
void fn_802EE564(char*, int);
void fn_802F58A0(char*, char*);
void fn_8026C03C(void);
void fn_801B4EC4(char*);
void fn_802E7CD4(char*);
void fn_8003AC08(int, int);
void fn_802DC678(char*, int);
void fn_8018151C(char*, int);
void fn_802F7158(char*);
void fn_802F6CB0(char*, int);
void fn_801C324C(char*);
void fn_80253DD4(char*);
void fn_80253B48(char*, int);
void fn_800879AC(char*, int);
void fn_80088720(char*, int);
void fn_801CD964(char*, int);
void fn_802E8040(char*);
void fn_802E7EFC(char*, int);
void fn_802EC018(char*);
void fn_802EBF38(char*, int);
void fn_8025BD5C(char*);
void fn_802809A0(char*);
void fn_8006D4A8(char*);
void fn_8021CA04(char*);
void fn_80256E24(char*);
void fn_801CB5D4(char*, char*);
void fn_801CADA8(char*);
void fn_802C7904(void);
void fn_801BFE2C(int);
void fn_802752B8(int);
void fn_80278330(char*);
void fn_80070F8C(int);
void fn_80057F1C(char*, int);
void fn_802F5764(char*, int);
void fn_802EC438(char*, int);
void fn_802F2048(char*, int);
void fn_80256818(char*, int);
void fn_80256DCC(char*, int);
void fn_8021B96C(char*, int);
void fn_80086624(char*, int);
void fn_801CA458(char*, int);
}
// Destroy a member array [o+begin, o+end) back to front through the element vtable at +0xc.
#define DESTROY(begin, end, stride) { \
    char* b_ = o + (begin); \
    if (b_) for (char* e_ = o + (end); e_ != b_; ) { e_ -= (stride); ((VC*)e_)->Dtor(0); } }

// World destructor (counterpart of fn_80064770): shut down and free the subsystems and their
// global shortcuts, the per-checkpoint buffers, HUD and menus, then destroy the member arrays
// back to front and the owned list, restore the base vtables, and free the object when asked.
extern "C" void fn_80064F30(char* o, int flags)
{
    F(char*, o, 0) = lbl_8036E688;
    F(char*, o, 0x1c) = lbl_8036E668;
    fn_80070E48(o);
    F(int, F(char*, o, 0x388c), 0x6cf1c) = 0;
    fn_801BC5D8(0, 0);
    fn_803091D4();
    fn_802F8504();
    fn_8028BFFC(lbl_803D5328);
    fn_802EE728(lbl_80405954);
    if (lbl_80405954) fn_802EE564(lbl_80405954, 3);
    lbl_80405954 = 0;
    fn_802F58A0(o + 0x1bac, o + 0x1b58);
    fn_802F58A0(o + 0x1bac, o + 0x1ae0);
    fn_8026C03C();
    fn_801B4EC4(lbl_803D3C58);
    fn_802E7CD4(lbl_803E0300);
    fn_8003AC08(F(int, lbl_80404EDC, 0x54a0), 0);
    if (lbl_80405948) fn_802DC678(lbl_80405948, 3);
    lbl_80405948 = 0;
    if (lbl_804060DC) fn_8018151C(lbl_804060DC, 3);
    lbl_804060DC = 0;
    if (lbl_8040596C) {
        fn_802F7158(lbl_8040596C);
        if (lbl_8040596C) fn_802F6CB0(lbl_8040596C, 3);
    }
    lbl_8040596C = 0;
    if (F(char*, o, 0x38f4)) ((V18*)F(char*, o, 0x38f4))->Dtor(3);
    fn_801C324C(lbl_804056A0);
    fn_80253DD4(lbl_80405778);
    if (lbl_80405778) fn_80253B48(lbl_80405778, 3);
    lbl_80405778 = 0;
    if (F(char*, o, 0x38f8)) {
        fn_800879AC(F(char*, o, 0x38f8), 3);
        F(char*, o, 0x38f8) = 0;
    }
    if (F(char*, o, 0x38fc)) {
        fn_80088720(F(char*, o, 0x38fc), 3);
        F(char*, o, 0x38fc) = 0;
    }
    F(int, o, 0x3900) = 0;
    if (F(char*, o, 0x2c)) {
        ((V18*)F(char*, o, 0x2c))->Dtor(3);
        F(char*, o, 0x2c) = 0;
    }
    if (lbl_804056D4) fn_801CD964(lbl_804056D4, 3);
    lbl_804056D4 = 0;
    fn_802E8040(lbl_8040594C);
    if (lbl_8040594C) fn_802E7EFC(lbl_8040594C, 3);
    lbl_8040594C = 0;
    fn_802EC018(lbl_80405950);
    if (lbl_80405950) fn_802EBF38(lbl_80405950, 3);
    lbl_80405950 = 0;
    lbl_8040572C = 0;
    lbl_804056B0 = 0;
    fn_8025BD5C(lbl_80405788);
    fn_802809A0(lbl_803D61C4);
    fn_8006D4A8(o);
    lbl_80405774 = 0;
    fn_8021CA04(lbl_80405750);
    fn_80256E24(lbl_80405780);
    ((V10*)lbl_8040577C)->Shutdown();
    lbl_8040577C = 0;
    lbl_80405750 = 0;
    lbl_80405754 = 0;
    lbl_80405780 = 0;
    for (unsigned i = 0; i < F(unsigned, o, 0x3f8); i++) {
        GP(char)* slot = (GP(char)*)(o + 0x3f0) + i;
        if (*slot) {
            fn_801CB5D4(lbl_803D53E4, *slot);
            ::operator delete(*slot);
            *slot = 0;
        }
    }
    fn_801CADA8(lbl_803D53E4);
    fn_802C7904();
    fn_801BFE2C(0);
    if (F(char*, o, 0x388c)) ((V198*)F(char*, o, 0x388c))->Dtor(3);
    if (F(char*, o, 0x3878)) ((V8*)F(char*, o, 0x3878))->Dtor(3);
    if (F(char*, o, 0x387c)) ((V198*)F(char*, o, 0x387c))->Dtor(3);
    if (F(char*, o, 0x3880)) ((V198*)F(char*, o, 0x3880))->Dtor(3);
    fn_802752B8(1);
    lbl_80405684 = 1;
    lbl_80404F64 = 0;
    fn_80278330(lbl_803D617C);
    fn_80070F8C(F(int, lbl_80404EDC, 0x54a4));

    DESTROY(0x3768, 0x3818, 0x58)
    DESTROY(0x3600, 0x3768, 0xb4)
    DESTROY(0x3528, 0x3600, 0x6c)
    DESTROY(0x32d0, 0x3528, 0x12c)
    DESTROY(0x3260, 0x32d0, 0x38)
    DESTROY(0x31d8, 0x3260, 0x44)
    DESTROY(0x2d18, 0x31d8, 0x260)
    DESTROY(0x2cd8, 0x2d18, 0x20)
    DESTROY(0x2c50, 0x2cd8, 0x44)
    DESTROY(0x2b90, 0x2c50, 0x60)
    DESTROY(0x2b08, 0x2b90, 0x44)
    DESTROY(0x2ac0, 0x2b08, 0x24)
    DESTROY(0x2a48, 0x2ac0, 0x3c)
    DESTROY(0x2718, 0x2a48, 0x198)
    DESTROY(0x26a8, 0x2718, 0x38)
    DESTROY(0x25f0, 0x26a8, 0x5c)
    DESTROY(0x1dd0, 0x25f0, 0x410)
    {
        char* b = o + 0x1c10;
        if (b) for (char* e = o + 0x1dd0; e != b; ) { e -= 0xe0; F(char*, e, 0x7c) = lbl_80345390; }
    }
    fn_80057F1C(o + 0x1bf0, 2);
    fn_802F5764(o + 0x1bac, 2);
    fn_802EC438(o + 0x1b58, 2);
    fn_802F2048(o + 0x1ae0, 2);
    List* l = (List*)(o + 0x1674);
    if (l->owns && l->head) {
        do {
            Node* n = l->head;
            l->head = n->next;
            if (l->tail == n) l->tail = n->prev;
            else n->next->prev = n->prev;
            if (l->owns) {
                if (n) ((V8*)n)->Dtor(3);
            } else {
                n->next = 0;
                n->prev = 0;
            }
            l->count--;
        } while (l->head);
    }
    fn_80256818(o + 0x164c, 2);
    fn_80256DCC(o + 0x1638, 2);
    fn_8021B96C(o + 0x534, 2);
    F(char*, o, 0x410) = lbl_80373600;
    fn_80086624(o + 0x20, 2);
    fn_801CA458(o + 4, 0);
    F(char*, o, 0) = lbl_80373740;
    if (flags & 1) ::operator delete(o);
}
