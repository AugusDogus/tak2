#include "port/types.h"
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xdb,0x926201fc=0xdb
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=1 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xe1,0x926201fc=0xe1
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=2 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xd9,0x926201fc=0xd9
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=3 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xc3,0x926201fc=0xc3
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=0xdb,0x926201fc=0xdb,0x92600034=0,0x92620034=0x47000000
// ppcdiff-run: PPC_RET=fn_801D5FBC=0x92500000,fn_801D5FBC=0x92500000,fn_802AB650=0 PPC_RETFSEQ=fn_802AB6B8=1.0 PPC_AFTER=fn_80252418:0x9230002c+0=0;fn_802523D0:0x92300020+0=0 PPC_POKE=0x803C5D4C=0,0x803C5D50=0,0x80405778=0x92300000,0x9230002c=0x92310000,0x92310000=0x92600000,0x92310014=0,0x92300020=0x92330000,0x92330000=0x92620000,0x92330014=0,0x92500034=0,0x92500038=0,0x9250003c=0,0x92600034=0x47000000,0x92600038=0,0x9260003c=0,0x92620034=0,0x92620038=0,0x9262003c=0,0x926001fc=5,0x926201fc=5 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_RET=fn_802AB650=9
#include "math/vec.h"
struct TypeId { U32 value, mask; };
struct Obj {
    U32 type;
    char pad4[0x34 - 4];
    Vec3f pos;                          // +0x34
    char pad40[0x1fc - 0x40];
    S32 state;                          // +0x1fc
};
struct ListNode { GP(Obj) obj; char pad[0x10]; GP(ListNode) next; };
struct List {
    GP(ListNode) head;
    S32 f4, f8;
    ListNode* Next(ListNode* n) { if (n) return n->next; return head; }
};
struct Lists { char pad0[0x20]; List hidden; List active; };   // +0x20, +0x2c
extern "C" {
extern GP(Lists) lbl_80405778;          // object lists
extern char lbl_803D5340[];             // message dispatcher
extern TypeId lbl_803C5D4C[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
Obj* fn_801D5FBC(void*, void*, int);
void fn_801CA81C(void*, int, int, void*, void*);
void fn_80252418(Obj*);                 // hide (moves to the hidden list)
void fn_802523D0(Obj*);                 // show (moves to the active list)
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }

// Script (object, kind, range2): hide every type 5D4C object of the given kind (state 0xdb,
// 0xe1, 0xd9, 0xc3) farther than sqrt(range2) from the object, and show hidden ones within it.
// Hiding/showing moves the node between lists, so iteration resumes from the previous node.
extern "C" void fn_800278C0(char* a, void* b) {
    Obj* o = fn_801D5FBC(a, b, 0);
    int kind = fn_802AB650(a, b);
    float r2 = fn_802AB6B8(a, b);
    switch (kind) {
    case 0: kind = 0xdb; break;
    case 1: kind = 0xe1; break;
    case 2: kind = 0xd9; break;
    case 3: kind = 0xc3; break;
    default: return;
    }
    Vec3f c = o->pos;
    ListNode* prev = 0;
    ListNode* it;
    for (it = lbl_80405778->active.head; it; it = lbl_80405778->active.Next(it)) {
        Obj* t = it->obj;
        if (IsType(t, lbl_803C5D4C) && t->state == kind) {
            Vec3f d;
            d = t->pos - c;
            float s = LenSq(d);
            if (s > r2) {
                fn_801CA81C(lbl_803D5340, 0x2014f, 0, 0, t);
                fn_80252418(t);
                it = prev;
            }
        }
        prev = it;
    }
    prev = 0;
    for (it = lbl_80405778->hidden.head; it; it = lbl_80405778->hidden.Next(it)) {
        Obj* t = it->obj;
        if (IsType(t, lbl_803C5D4C) && t->state == kind) {
            Vec3f d;
            d = t->pos - c;
            float s = LenSq(d);
            if (s < r2) {
                fn_801CA81C(lbl_803D5340, 0x2014f, 1, 0, t);
                fn_802523D0(t);
                it = prev;
            }
        }
        prev = it;
    }
}
