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
extern GP(char) gSound;
int Audio__DestroySfxPlayer(char*, int, int);
int fn_8025CD2C(char*, const char*);
void EventListener__Destroy(Mgr*, int);
}
// Destructor: release the sound bank, return all entries to the pool, free the pool blocks,
// clear the list, then the base.
extern "C" void fn_80082D90(Mgr* o, int flags)
{
    o->vt = lbl_80368778;
    Audio__DestroySfxPlayer(gSound, o->sound, 0);
    o->sound = 0;
    fn_8025CD2C(gSound, "Napalm");
    o->list.~PoolList();
    EventListener__Destroy(o, flags);
}
