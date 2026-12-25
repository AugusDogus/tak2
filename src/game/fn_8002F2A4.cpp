#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(struct ObjLists) gActorMgr;              // object lists (+0x2c active, +0x20 hidden)
extern TypeId kClass_Simple[], kClass_Pickup[];

extern F32 lbl_803478D0[];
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

// Nearest type 5D1C object (other than self) whose state is in states[0..n) to pos, searching
// the active list and then the hidden list.
extern "C" char* fn_8002F2A4(S32* states, int n, Vec3f* pos, char* self) {
    float best = lbl_803478D0[0];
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
        if (o != self && (F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value) {
            int st = F(int, o, 0x1fc);
            int i;
            for (i = 0; i < n && st != states[i]; i++) {}
            if (i != n) {
                Vec3f d = *pos - F(Vec3f, o, 0x34);
                float dd = (d * d).Ref().Sum();
                if (dd < best) {
                    best = dd;
                    res = o;
                }
            }
        }
    } while (it);
    return res;
}
