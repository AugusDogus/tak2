#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
extern GP(char) gCameraMgr;              // cameras (0xe0 bytes each)
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
char* ts_PopActor(void*, void*, int);
char* CameraList_Find(void*, int);           // camera mode object by id

extern GP(char) gActorMgr;
extern TypeId kClass_Simple[];
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script: push the first type 5D1C object in state 0xc2, or 0.
extern "C" void RiftWorld__GetRiftKillCActor(char* a, void* b) {
    ListNode* it = F(ListNode*, gActorMgr, 0x2c);
    char* L = gActorMgr;
    for (; it; ) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value && F(int, o, 0x1fc) == 0xc2) {
            ts_PushInt(a, b, (int)o);
            return;
        }
        if (it) it = it->next;
        else it = F(ListNode*, gActorMgr, 0x2c);
    }
    ts_PushInt(a, b, 0);
}
