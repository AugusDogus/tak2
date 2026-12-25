#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x14]; GP(Node) head; };
struct TypeId { S32 val; S32 mask; };
struct Actor { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual int SaveSize(); };
extern "C" {
extern GP(Actors) gActorMgr;
extern TypeId kClass_Simple[];
int fn_80073EAC(Actor*);
int fn_802A5D84(int);
int fn_80072810(char*, Actor*);
int fn_800883AC(char*, Actor*);
int fn_80088418(char*, int);
}
static inline Node* Next(Node* c)
{
    Actors* a = gActorMgr;
    if (c) return c->next;
    return a->head;
}
// Size of the actor block: 0x60 per saved actor plus its own data and (for scripted actors) its script state.
extern "C" int fn_80072840(char* o)
{
    int n = 0;
    for (Node* c = Next(0); c; c = Next(c)) {
        Actor* x = (Actor*)c->obj;
        U32 k = fn_80073EAC(x);
        switch (k) {
        case 0:
            if (fn_802A5D84(F(int, x, 0x80))) {
                if (fn_80072810(o, x)) {
                    n += x->SaveSize();
                    if ((x->id & kClass_Simple[0].mask) == kClass_Simple[0].val && (F(U32, x, 0x108) & 0x10000000) &&
                        F(int, F(char*, o, 0x38), 4)) {
                        int h = fn_800883AC(F(char*, o, 0x38), x);
                        int s = fn_80088418(F(char*, o, 0x38), h);
                        s += ((fn_80088418(F(char*, o, 0x38), h) ^ 0xf) + 1) & 0xf;
                        n += s;
                    }
                }
                n += 0x60;
            }
            break;
        case 1:
        case 2:
        case 3:
            if (fn_80072810(o, x)) {
                if (F(int, o, 0x50) == 0) n += x->SaveSize();
                if ((x->id & kClass_Simple[0].mask) == kClass_Simple[0].val && (F(U32, x, 0x108) & 0x10000000) &&
                    F(int, F(char*, o, 0x38), 4)) {
                    int h = fn_800883AC(F(char*, o, 0x38), x);
                    int s = fn_80088418(F(char*, o, 0x38), h);
                    s += ((fn_80088418(F(char*, o, 0x38), h) ^ 0xf) + 1) & 0xf;
                    n += s;
                }
            }
            n += 0x60;
            break;
        }
    }
    return n;
}
