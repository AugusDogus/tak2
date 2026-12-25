#ifndef GAME_INLINE_PROTAGONISTS_H
#define GAME_INLINE_PROTAGONISTS_H
// Small helpers of the files that move the protagonists and resolve their contacts.
#include "game/collision_mgr.h"
#include "game/pool.h"
#include "game/rigid_body.h"
#include "game/vtab.h"

// Deletes the touches that belong to the contact.
inline Contact::~Contact()
{
    while (touches) {
        Touch* t = touches;
        if (t->owned) {
            touches = t->next;
            if (t) PoolDelete(t);
        } else {
            touches = t->next;
        }
    }
}

// The actor of a node of ProtagonistGroup.
static inline CProtagonist* ActorOf(ActorListNode* node) { return (CProtagonist*)(CActor*)node->actor; }
// CProtagonist::BeginStep as the groups call it: they do not set dt.
struct SteppedActor {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS1(d)
    virtual void BeginStep();
};
static inline void BeginStep(CProtagonist* actor) { ((SteppedActor*)actor)->BeginStep(); }

static inline int HasAny(U32 bits, U32 mask)
{
    int any = 1;
    if (!(bits & mask)) any = 0;
    return any;
}

static inline Contact* NewContact(MarkPool* p)
{
    if (p) return new (p) Contact(p);
    return new Contact(p);
}
static inline void SetEntities(Contact* c, CStageEntity* a, CStageEntity* b) { c->a = a; c->b = b; }

// The member Contact::touches as a list.
struct TouchList {
    GP(Touch) head;

    void Remove(Touch* t)
    {
        if (t->prev) t->prev->next = t->next;
        else head = t->next;
        if (t->next) t->next->prev = t->prev;
    }
    // Takes t out of another list and makes it the first of this one, before `rest`.
    void Take(TouchList* from, Touch* t, Contact* contact, Touch* rest)
    {
        from->Remove(t);
        t->next = rest;
        t->contact = contact;
        t->prev = 0;
        head = t;
    }
};
static inline TouchList* Touches(Contact* c) { return (TouchList*)&c->touches; }

// The static world and the terrain in place of the other actor of a contact.
static inline CActor* Statics() { return (CActor*)(CStageEntity*)&gCollision->statics; }
static inline CActor* Terrain() { return (CActor*)(CStageEntity*)&gCollision->terrain; }

#endif
