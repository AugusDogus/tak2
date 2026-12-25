#ifndef GAME_CONTACT_LIST_H
#define GAME_CONTACT_LIST_H
// The result of a query. Not in game/collision.h: in the game unit its vtable lies in front of that of ActorInterface.
#include "game/check.h"
#include "game/collision.h"
#include "game/pool.h"

// Result of a query: the contacts found (name from the class evidence, descriptive). Its destructor deletes the owned ones.
struct PooledListChunk : PooledObject {
    GP(Contact) items;          // 0x14
    PooledListChunk(MarkPool* p) : PooledObject(p)
    {
        items = 0;
    }
    void Add(Contact* n, int own);
    virtual ~PooledListChunk(); // slot 0, 0x80003EC8, vtable 0x80344E50
};
SIZE_CHECK(PooledListChunk, 0x18);

inline Contact* Contact::First(const PooledListChunk* list) { return list->items; }
inline void PooledListChunk::Add(Contact* n, int own)
{
    Contact* head = items;
    n->list = this;
    n->prev = 0;
    n->next = head;
    n->owned = own;
    items = n;
}

// Deletes the contacts that belong to the list.
inline PooledListChunk::~PooledListChunk()
{
    while (items) {
        Contact* c = items;
        if (c->owned) {
            items = c->next;
            if (c) PoolDelete(c);
        } else {
            items = c->next;
        }
    }
}

#endif
