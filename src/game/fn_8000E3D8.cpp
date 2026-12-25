#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern TypeId lbl_803C5D3C[];
struct List;
extern GP(List) gActorMgr;              // object list (head at +0x14)

char* ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
int fn_80200778(void*, F32*, Vec3f*, F32*);   // trigger reference point
void fn_80200884(void*, Vec3f*);
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };
struct List {
    char pad[0x14];
    GP(ListNode) first;
    ListNode* First() { return first; }
    ListNode* Next(ListNode* n) { if (n) return n->next; return first; }
};

// Script: first trigger of type lbl_803C5D3C whose point is within range of object arg0 (or of
// the caller); if arg0 was given, the trigger is told the caller's position.
extern "C" void VineAttach__CheckForAttachedRope(char* a, void* b) {
    char* o = ts_PopInt(a, b);
    char* self = F(char*, a, 0xc8);
    Vec3f p = F(Vec3f, self, 0x34);
    if (o) p = F(Vec3f, o, 0x34);
    char* found = 0;
    ListNode* n = gActorMgr->First();
    while (n) {
        char* t = n->obj;
        if ((F(unsigned, t, 0x0) & lbl_803C5D3C[0].mask) == lbl_803C5D3C[0].value) {
            float u, w;
            Vec3f q;
            if (fn_80200778(t, &u, &q, &w)) {
                Vec3f d = q - p;
                if ((d * d).Ref().Sum() < 0.0100000007f) {
                    if (o) fn_80200884(t, &F(Vec3f, self, 0x34));
                    found = t;
                    break;
                }
            }
        }
        n = gActorMgr->Next(n);
    }
    ts_PushInt(a, b, (int)found);
}
