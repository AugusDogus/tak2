// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=0,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92ff0000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92000000,0x92f00110=0x93200000,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92ff0000,0x92f00210=0x0,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f00100,0x93200014=0x92f00100,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=1,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92ff0000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92000000,0x92f00110=0x93200000,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92ff0000,0x92f00210=0x0,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f70000,0x93200014=0x92f60000,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=0,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92000000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92ff0000,0x92f00110=0x0,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92ff0000,0x92f00210=0x0,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f70000,0x93200014=0x92f60000,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=0,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92ff0000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92ff0000,0x92f00110=0x0,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92000000,0x92f00210=0x93200000,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f00200,0x93200014=0x92f60000,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=1,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92ff0000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92ff0000,0x92f00110=0x0,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92000000,0x92f00210=0x0,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f70000,0x93200014=0x92f60000,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=1 PPC_POKE=0x80405750=0x92a00000,0x92a010e4=0x92b00000,0x92b00050=0x92c00000,0x92b00040=0x92d00000,0x92c00000=0x92e00000,0x92c00004=3,0x92c00008=8,0x92c0000c=4,0x92c00010=0,0x92000160=0x93000000,0x92000164=0x93100000,0x92000168=0,0x92e00000=0x92f00000,0x92f00014=0x92ff0000,0x92f00010=0x0,0x92f00018=0x92f80000,0x92f0001c=0x92f90000,0x92e00004=0x92f00100,0x92f00114=0x92ff0000,0x92f00110=0x0,0x92f00118=0x92f80000,0x92f0011c=0x92f90000,0x92e00008=0x92f00200,0x92f00214=0x92ff0000,0x92f00210=0x0,0x92f00218=0x92f80000,0x92f0021c=0x92f90000,0x93200010=0x92f70000,0x93200014=0x92f60000,0x9320001c=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000,a2=0 PPC_POKE=0x80405750=0,0x92000160=0,0x92000164=0,0x92000168=0x93000000
// ppcdiff-run: PPC_RANDDATA=1 PPC_SEEDSTUB=1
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
extern "C" GP(World) lbl_80405750;
extern "C" {
extern char lbl_80381258[];
void fn_80284404(void*);
void fn_802C36F4(void*, int);
void fn_801BAC74(void*);
void fn_8023A8B4(void*, int);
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
extern "C" void fn_8025013C(Obj* o, int flag)
{
    o->vt = lbl_80381258;
    if (lbl_80405750)
        lbl_80405750->spawner->Forget(o);
    fn_80284404(o);
    if (o->table) fn_802C36F4(o->table, 3);
    if (o->ids) fn_801BAC74(o->ids);
    if (o->offsets) fn_801BAC74(o->offsets);
    fn_8023A8B4(o, flag);
}
