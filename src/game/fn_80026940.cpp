#include "port/types.h"
#include "game/array.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct TypeId { U32 value, mask; };
extern "C" {
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
char* ts_PopActor(void*, void*, int);

extern GP(char) gActorMgr;
extern TypeId kClass_Simple[];
extern char lbl_8034722C[];   // "strParent"
int ts_PopInt(void*, void*);
const char* ScriptGetVariableString(void*, int, const char*, S32*);
int strcasecmp(const char*, const char*);   // strcmp
}
struct ListNode { GP(char) obj; char pad[0x10]; GP(ListNode) next; };

// Script (array): append every type 5D1C object in state 0x97 from both object lists
// (+0x2c, +0x20); push how many were found.
extern "C" void Nightmare__FillListWithNightmareObjects(char* a, void* b) {
    Array<GP(void)>* arr = (Array<GP(void)>*)ts_PopInt(a, b);
    int n = 0;
    void* e1;
    void* e2;
    ListNode* it = F(ListNode*, gActorMgr, 0x2c);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value && F(int, o, 0x1fc) == 0x97) {
            e1 = o;
            arr->Add(e1);
            n++;
        }
        char* L = gActorMgr;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x2c);
    }
    it = F(ListNode*, gActorMgr, 0x20);
    char* L2 = gActorMgr;
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value && F(int, o, 0x1fc) == 0x97) {
            e2 = o;
            arr->Add(e2);
            L2 = gActorMgr;
            n++;
        }
        if (it) it = it->next;
        else it = F(ListNode*, L2, 0x20);
    }
    ts_PushInt(a, b, n);
}
