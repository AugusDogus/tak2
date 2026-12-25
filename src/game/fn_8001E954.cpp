#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gDinkMeters;   // meters HUD
extern GP(char) gActorMgr;   // object lists
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);

extern TypeId kClass_Missile[];
extern F32 lbl_803469F4[];
void CActor_MarkForDeath(void*, float);
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: CActor_MarkForDeath(o, 0) for every object of type kClass_Missile (list +0x14).
extern "C" void DinkPhoenix__KillMissiles(void) {
    ListNode* n = F(ListNode*, gActorMgr, 0x14);
    while (n) {
        char* o = n->obj;
        if (o && (F(unsigned, o, 0) & kClass_Missile[0].mask) == kClass_Missile[0].value)
            CActor_MarkForDeath(o, lbl_803469F4[0]);
        char* L = gActorMgr;
        if (n) n = n->next;
        else n = F(ListNode*, L, 0x14);
    }
}
