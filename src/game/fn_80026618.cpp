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

// Script (array): append every type 5D1C object in state 0x3f/0x40 whose "strParent" names the
// caller's model, from both object lists (+0x2c, +0x20); push how many were found.
extern "C" void Nightmare__FillSrLacList(char* a, void* b) {
    Array<GP(void)>* arr = (Array<GP(void)>*)ts_PopInt(a, b);
    int n = 0;
    int t1;
    void* e1;
    int t2;
    void* e2;
    ListNode* it = F(ListNode*, gActorMgr, 0x2c);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value) {
            int st = F(int, o, 0x1fc);
            if (st == 0x3f) goto ok1;
            if (st == 0x40) {
            ok1:
                char* self = F(char*, a, 0xc8);
                const char* par = ScriptGetVariableString(F(void*, o, 0x80), 3, lbl_8034722C, &t1);
                if (strcasecmp(F(char*, self, 0x80) + 0xd0, par) == 0) {
                    e1 = o;
                    arr->Add(e1);
                    n++;
                }
            }
        }
        char* L = gActorMgr;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x2c);
    }
    it = F(ListNode*, gActorMgr, 0x20);
    while (it) {
        char* o = it->obj;
        if ((F(unsigned, o, 0) & kClass_Simple[0].mask) == kClass_Simple[0].value) {
            int st = F(int, o, 0x1fc);
            if (st == 0x3f) goto ok2;
            if (st == 0x40) {
            ok2:
                char* self = F(char*, a, 0xc8);
                const char* par = ScriptGetVariableString(F(void*, o, 0x80), 3, lbl_8034722C, &t2);
                if (strcasecmp(F(char*, self, 0x80) + 0xd0, par) == 0) {
                    e2 = o;
                    arr->Add(e2);
                    n++;
                }
            }
        }
        char* L = gActorMgr;
        if (it) it = it->next;
        else it = F(ListNode*, L, 0x20);
    }
    ts_PushInt(a, b, n);
}
