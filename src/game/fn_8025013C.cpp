#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" {
void* memset(void*, int, unsigned);
void* memmove(void*, const void*, unsigned);
}
#endif
struct Link;
struct LinkList {
    GP(Link) head;
    GP(Link) tail;
    S32 f8;
    S32 count;
    void Remove(Link* n);
};
struct Group {
    char pad0[0x10];
    LinkList list;
};
// Pool node that ties an object to the group it was spawned by.
struct Link {
    GP(Link) nextFree;
    char pad4[0xc];
    GP(Group) group;
    GP(void) obj;
    GP(Link) prev;
    GP(Link) next;
};
inline void LinkList::Remove(Link* n)
{
    if (head == n) head = n->next;
    else n->prev->next = n->next;
    if (tail == n) tail = n->prev;
    else n->next->prev = n->prev;
    n->prev = 0;
    n->next = 0;
    count--;
}
struct LinkArray {
    GP(GP(Link)) data;
    S32 count, cap, grow, clearOnFree;
    GP(Link)& Get(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data[i];
    }
    GP(Link)* Slot(int i)
    {
        int n = count;
        while (i < 0)
            i += n;
        while (i >= n)
            i -= n;
        return data + i;
    }
    void RemoveAt(int i)
    {
        if (i >= 0) {
            if (i < count) goto ok;
            return;
        }
        i = count - 1;
    ok:
        GP(Link)* p = data + i;
        int next = i + 1;
        int tail = count - next;
        if (tail > 0) memmove(p, p + 1, tail * 4);
        count--;
        if (clearOnFree)
            memset(data + count, 0, 4);
    }
};
struct LinkRef {
    GP(LinkArray) a;
    S32 owns;
    int Count() const { return a->count; }
    void Remove(int i)
    {
        if (owns) {
            GP(Link)* p = a->Slot(i);
            if (p) PORT_DELETE(*p);
        }
        a->RemoveAt(i);
    }
};
struct Spawner {
    char pad0[0x40];
    GP(Link) freeLinks;
    char pad44[0xc];
    LinkRef links;
    void Free(Link* n)
    {
        if (n) {
            n->nextFree = freeLinks;
            freeLinks = n;
        }
    }
    // Drops the link of an object that goes away.
    void Forget(void* obj)
    {
        int n = links.Count();
        for (int i = 0; i < n; i++) {
            Link* l = links.a->Get(i);
            if (l->obj == obj) {
                if (l->group) {
                    l->group->list.Remove(l);
                    l->group = 0;
                }
                Free(l);
                links.Remove(i);
                return;
            }
        }
    }
};
struct World {
    char pad0[0x10e4];
    GP(Spawner) spawner;
};
extern "C" GP(World) gCollision;
extern "C" {
extern char CProtagonist__vtable[];
void Attacher__FreeAllForOwner(void*);
void CollisionVolumeSet__Destroy(void*, int);
int MemFree(void*);
void CActor__dtor(void*, int);
}
struct Obj {
    char pad0[0x30];
    GP(char) vt;
    char pad34[0x12c];
    GP(void) table;
    GP(void) ids;
    GP(void) offsets;
};
// Destructor: drops the spawner link and the part tables.
extern "C" void CProtagonist__dtor(Obj* o, int flag)
{
    o->vt = CProtagonist__vtable;
    if (gCollision)
        gCollision->spawner->Forget(o);
    Attacher__FreeAllForOwner(o);
    if (o->table) CollisionVolumeSet__Destroy(o->table, 3);
    if (o->ids) MemFree(o->ids);
    if (o->offsets) MemFree(o->offsets);
    CActor__dtor(o, flag);
}
