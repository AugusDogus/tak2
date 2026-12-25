#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gWorld;
extern GP(char) gGame;
extern GP(char) gActorMgr;
extern S32 lbl_803A150C[];   // player colours
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);
char* ts_PopString(void*, void*, S32*);
void* Heap_New(int);                 // new
int sprintf(char*, const char*, ...);     // sprintf

extern TypeId kClass_Enemy[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: count active objects of type kClass_Enemy not in state 5.
extern "C" void DinkyGames__GetEnemyCount(char* a, void* b) {
    int n = 0;
    for (ListNode* it = F(ListNode*, gActorMgr, 0x14); it; it = it->next) {
        char* o = it->obj;
        if (F(int, o, 0x94) && (F(unsigned, o, 0) & kClass_Enemy[0].mask) == kClass_Enemy[0].value &&
            F(int, o, 0x928) != 5)
            n++;
    }
    ts_PushInt(a, b, n);
}
