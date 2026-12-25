#include "port/types.h"
extern "C" void fn_80081634(void*, int);
struct Ent {
    GP(Ent) prev;
    GP(Ent) next;
};
struct Blocks {
    GP(GP(char)) data;
    S32 count;
    GP(char)& operator[](int i) { return data[i]; }
    ~Blocks() { if (data) delete data; }
};
struct Pool {
    GP(Ent) head;
    S32 n;
    GP(Blocks) blocks;
    S32 used;
    void Free(Ent* e)
    {
        if (e) {
            fn_80081634(e, 2);
            e->prev = head;
            head = e;
        }
    }
    ~Pool()
    {
        if (blocks) {
            int c = blocks->count;
            for (int i = 0; i < c; i++)
                if ((*blocks)[i]) delete[] (*blocks)[i];
            if (blocks) delete blocks;
            blocks = 0;
        }
    }
};
struct List {
    GP(Ent) head;
    GP(Ent) tail;
    S32 owns;
    S32 count;
    void Remove(Ent* e)
    {
        if (head == e) head = e->next;
        else e->prev->next = e->next;
        if (tail == e) tail = e->prev;
        else e->next->prev = e->prev;
        e->prev = 0;
        e->next = 0;
        count--;
    }
    void Delete(Ent* e)
    {
        if (head == e) head = e->next;
        else e->prev->next = e->next;
        if (tail == e) tail = e->prev;
        else e->next->prev = e->prev;
        if (owns) {
            if (e) fn_80081634(e, 3);
        } else {
            e->prev = 0;
            e->next = 0;
        }
        count--;
    }
    ~List()
    {
        if (owns)
            while (head) Delete(head);
    }
};
struct PoolList : List {
    Pool pool;
    void Free(Ent* e) { Remove(e); pool.Free(e); }
    ~PoolList()
    {
        while (head) Free(head);
    }
};
struct Mgr {
    char pad[0x18];
    GP(char) vt;
    PoolList list;
    S32 sound;
};
extern "C" {
extern char lbl_80368778[];
extern GP(char) lbl_80405788;
int fn_8025D4B0(char*, int, int);
int fn_8025CD2C(char*, const char*);
void fn_801CA458(Mgr*, int);
}
// Destructor: release the sound bank, return all entries to the pool, free the pool blocks,
// clear the list, then the base.
extern "C" void fn_80082D90(Mgr* o, int flags)
{
    o->vt = lbl_80368778;
    fn_8025D4B0(lbl_80405788, o->sound, 0);
    o->sound = 0;
    fn_8025CD2C(lbl_80405788, "Napalm");
    o->list.~PoolList();
    fn_801CA458(o, flags);
}
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,a1+0x20=0x92610000,a1+0x28=2,a1+0x2c=0,a1+0x24=1,a1+0x34=0x92700000,0x92700004=2,0x92700000=0x92710000,0x92710000=0x92720000,0x92710004=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0x92600000,0x92600000=0,0x92600004=0x92610000,0x92610000=0x92600000,0x92610004=0,a1+0x20=0x92610000,a1+0x28=2,a1+0x2c=0,a1+0x24=0,a1+0x34=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x24=1,a1+0x34=0x92700000,0x92700004=0,0x92700000=0
// ppcdiff-run: PPC_POKE=a1+0x1c=0,a1+0x34=0
