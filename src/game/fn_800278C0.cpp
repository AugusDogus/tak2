#include "port/types.h"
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
extern GP(Lists) gActorMgr;          // object lists
extern char gEvents[];             // message dispatcher
extern TypeId kClass_Mover[];
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
Obj* ts_PopActor(void*, void*, int);
void CEventDispatcher_SendTo(void*, int, int, void*, void*);
void fn_80252418(Obj*);                 // hide (moves to the hidden list)
void fn_802523D0(Obj*);                 // show (moves to the active list)
}
static inline bool IsType(Obj* o, TypeId* t) { return (o->type & t->mask) == t->value; }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }

// Script (object, kind, range2): hide every type 5D4C object of the given kind (state 0xdb,
// 0xe1, 0xd9, 0xc3) farther than sqrt(range2) from the object, and show hidden ones within it.
// Hiding/showing moves the node between lists, so iteration resumes from the previous node.
extern "C" void Planetarium__MonitorLOD(char* a, void* b) {
    Obj* o = ts_PopActor(a, b, 0);
    int kind = ts_PopInt(a, b);
    float r2 = ts_PopFloat(a, b);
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
    for (it = gActorMgr->active.head; it; it = gActorMgr->active.Next(it)) {
        Obj* t = it->obj;
        if (IsType(t, kClass_Mover) && t->state == kind) {
            Vec3f d;
            d = t->pos - c;
            float s = LenSq(d);
            if (s > r2) {
                CEventDispatcher_SendTo(gEvents, 0x2014f, 0, 0, t);
                fn_80252418(t);
                it = prev;
            }
        }
        prev = it;
    }
    prev = 0;
    for (it = gActorMgr->hidden.head; it; it = gActorMgr->hidden.Next(it)) {
        Obj* t = it->obj;
        if (IsType(t, kClass_Mover) && t->state == kind) {
            Vec3f d;
            d = t->pos - c;
            float s = LenSq(d);
            if (s < r2) {
                CEventDispatcher_SendTo(gEvents, 0x2014f, 1, 0, t);
                fn_802523D0(t);
                it = prev;
            }
        }
        prev = it;
    }
}
