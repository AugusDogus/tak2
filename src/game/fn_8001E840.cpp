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

extern TypeId kClass_Pickup[];
int fn_8020CAE0(int);   // random index below n
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: push a random object of type kClass_Pickup in state 0x5c (list +0x2c), or 0.
extern "C" void DinkPhoenix__FindSunspriteTarget(char* a, void* b) {
    char* found[6];
    int n = 0;
    char* L = gActorMgr;
    ListNode* it = F(ListNode*, L, 0x2c);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Pickup[0].mask) == kClass_Pickup[0].value && F(int, o, 0x1fc) == 0x5c)
            found[n++] = o;
        if (it) it = it->next;
        else it = F(ListNode*, gActorMgr, 0x2c);
    }
    char* r = 0;
    if (n) r = found[fn_8020CAE0(n)];
    ts_PushInt(a, b, (int)r);
}
