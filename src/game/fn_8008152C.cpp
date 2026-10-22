#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
struct Node { GP(char) obj; char pad4[0x14 - 4]; GP(Node) next; };
struct Actors { char pad[0x2c]; GP(Node) head; };
struct TypeId { S32 val; S32 mask; };
struct Actor { S32 id; char pad4[0x30 - 4]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void Release(int); };
extern "C" {
extern GP(Actors) lbl_80405778;
extern TypeId lbl_803C5D9C[];
extern const F32 lbl_80354BD8[];
void fn_8023AF58(void*, float);
}
static inline Node* Next(GP(Node)* h, Node* c)
{
    if (c) return c->next;
    return *h;
}
// Detach every projectile owned by `owner` (or using definition `def`): clear owner/id, fade out, release the dead ones (the 0.0 constant stays extern: lbl_80354BD8 carries trailing data).
extern "C" void fn_8008152C(void* o, char* owner, char* def)
{
    Actors* a = lbl_80405778;
    if (!a) return;
    GP(Node)* head = &a->head;
    for (Node* c = *head; c; c = Next(head, c)) {
        Actor* x = (Actor*)c->obj;
        if ((x->id & lbl_803C5D9C[0].mask) == lbl_803C5D9C[0].val &&
            (F(char*, x, 0x374) == owner || F(char*, x, 0x34c) == def)) {
            F(int, x, 0x374) = 0;
            F(int, x, 0x28) = 0;
            fn_8023AF58(x, lbl_80354BD8[0]);
            int dead = 0;
            if (F(int, x, 0x8c) && F(int, x, 0x90) <= 0) dead = 1;
            if (dead && x) x->Release(3);
        }
    }
}
