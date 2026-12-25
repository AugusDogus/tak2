#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(struct ObjLists) gActorMgr;              // object lists (+0x2c active, +0x20 hidden)
extern TypeId kClass_Simple[], kClass_Pickup[];

}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

struct ObjLists {
    char pad[0x20];
    GP(ListNode) hidden;
    char pad2[8];
    GP(ListNode) active;
    ListNode* NextActive(ListNode* n) { if (n) return n->next; return active; }
    ListNode* NextHidden(ListNode* n) { if (n) return n->next; return hidden; }
};

// Model flag test (props +0x104).
static inline unsigned Has(char* o, unsigned m) { return F(unsigned, F(char*, o, 0x80), 0x104) & m; }

static inline int IsA(char* o, TypeId* t) { return (F(unsigned, o, 0) & t->mask) == t->value; }
static inline float LenSq(const Vec3f& d) { return (d * d).Ref().Sum(); }

static inline Vec3f& Pos(char* o) { return F(Vec3f, o, 0x34); }
// Nearest type 5D1C object to from (excluding from and excl) whose state is in states[0..n),
// searching the active then the hidden list. With filter, skips busy 5E5C objects and applies
// from-state specific model-flag rules (0x29, 0x18, 0x14/0x1e).
extern "C" char* fn_8002F040(S32* states, int n, char* from, char* excl, int filter) {
    int fst = -1;
    if (IsA(from, kClass_Simple)) fst = F(int, from, 0x1fc);
    float best = 3.39e38f;
    char* res = 0;
    int first = 1;
    ListNode* it = gActorMgr->active;
    if (it) do {
        char* o = it->obj;
        if (first) {
            it = gActorMgr->NextActive(it);
            if (!it) {
                it = gActorMgr->hidden;
                first = 0;
            }
        } else {
            it = gActorMgr->NextHidden(it);
        }
        if (o == from || o == excl) continue;
        if (!IsA(o, kClass_Simple)) continue;
        int st = F(int, o, 0x1fc);
        int i;
        for (i = 0; i < n && st != states[i]; i++) {}
        if (i == n) continue;
        if (filter) {
            if (IsA(o, kClass_Pickup) && F(int, o, 0x5e0)) continue;
            if (fst == 0x29) {
                if (st == 0x9a || st == 0xab) {
                    if (!Has(o, 1)) continue;
                }
            } else if (fst == 0x18) {
                if (Has(o, 0x200000)) continue;
                if (st == 0x17 && Has(o, 1)) continue;
                if (st == 0x1e && Has(o, 0x80)) continue;
            } else if (fst == 0x14) {
                if (st == 0x17) {
                    if (!Has(o, 1)) continue;
                }
            } else if (fst == 0x1e) {
                if (st == 0x17) {
                    if (!Has(o, 1)) continue;
                }
            }
        }
        float dd = LenSq(Pos(from) - Pos(o));
        if (dd < best) {
            best = dd;
            res = o;
        }
    } while (it);
    return res;
}
