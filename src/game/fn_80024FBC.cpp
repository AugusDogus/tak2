#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
int ts_PopInt(void*, void*);
void ts_PushInt(void*, void*, int);
void CActor_MarkForDeath(void*, float);

extern GP(char) gActorMgr;
extern TypeId kClass_Enemy[];
extern F32 lbl_803471AC[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: CActor_MarkForDeath(o, 0) for every object of type kClass_Enemy with +0x864 == 1.
extern "C" void Enemy__KillAllSpawned(void) {
    ListNode* n = F(ListNode*, gActorMgr, 0x2c);
    while (n) {
        char* o = n->obj;
        if ((F(unsigned, o, 0) & kClass_Enemy[0].mask) == kClass_Enemy[0].value && F(int, o, 0x864) == 1)
            CActor_MarkForDeath(o, lbl_803471AC[0]);
        char* L = gActorMgr;
        if (n) n = n->next;
        else n = F(ListNode*, L, 0x2c);
    }
}
