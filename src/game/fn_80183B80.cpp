#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" {
extern char CQuery__vtable[];              // vtable
void Heap_Delete(void*);                 // delete
}
struct Node { char pad[0x10]; virtual void Destroy(int mode); };
// Give a pooled node back to its pool (pool: storage +0, head key +0xc, head offset +0x10; node: next offset +4,
// previous offset +8, key +0xc): unlinked at the head or in the middle of the pool's used list.
static inline void Unlink(char* pool, char* n)
{
    if (F(S32, n, 0xc) == F(S32, pool, 0xc)) {
        S32 next = F(S32, n, 4);
        F(S32, pool, 0x10) = next;
        if (next == -1) {
            F(S32, pool, 0xc) = 0;
        } else {
            char* e = F(GP(char), pool, 0) + next;
            S32 k = F(S32, e, 0xc);
            F(S32, pool, 0xc) = k;
            F(S32, e, 8) = k;
        }
    } else {
        F(S32, F(GP(char), pool, 0) + F(S32, n, 8), 4) = F(S32, n, 4);
        S32 next = F(S32, n, 4);
        if (next != -1) F(S32, F(GP(char), pool, 0) + next, 8) = F(S32, n, 8);
    }
}
// Destructor of an object (o) owning a node (+0x40, when +0x44 is set; pooled nodes are destroyed in place and
// returned to their pool, others deleted) and a list handle (+0x48: unlinked from its owner's list, its node
// destroyed and returned to the owner's pool, the handle cleared). Bit 0 of flags frees the object.
extern "C" void fn_80183B80(char* o, int flags)
{
    F(GP(char), o, 0x30) = CQuery__vtable;
    if (F(S32, o, 0x44) != 0) {
        char* n = F(GP(char), o, 0x40);
        if (n != 0) {
            if (F(GP(char), n, 0) != 0) {
                ((Node*)n)->Destroy(2);
                Unlink(F(GP(char), n, 0), n);
            } else {
                ((Node*)n)->Destroy(3);
            }
        }
    }
    char* l = o + 0x48;
    if (F(GP(char), o, 0x48) != 0) {
        char* owner = F(GP(char), F(GP(char), o, 0x48), 0);
        if (l == F(GP(char), owner, 0x30)) F(GP(char), owner, 0x30) = F(GP(char), l, 4);
        F(GP(char), F(GP(char), l, 4), 8) = F(GP(char), l, 8);
        if (F(GP(char), l, 8) != 0) F(GP(char), F(GP(char), l, 8), 4) = F(GP(char), l, 4);
        F(GP(Node), o, 0x48)->Destroy(2);
        Unlink(owner, F(GP(char), o, 0x48));
        F(GP(char), l, 0) = 0;
        F(GP(char), l, 4) = 0;
        F(GP(char), l, 8) = 0;
        F(S32, l, 0xc) = 0;
        F(S32, l, 0x10) = -1;
    }
    if (flags & 1) Heap_Delete(o);
}
