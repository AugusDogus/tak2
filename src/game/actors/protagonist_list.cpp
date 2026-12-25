// Movement of the protagonists that no other moving actor can reach: each one alone against the terrain and the static world.
#define OWNS_8025013C
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/simple.h"

// Result bits of CProtagonist::Protagonist_v31. Any other bits are only passed on.
enum {
    kResolvedAgain = 1,     // it was moved, so the contacts have to be found again
    kResolvedAccept = 2,    // the step ends here
    kResolvedTooFar = 4     // the step was too long
};

extern "C" {
extern char lbl_80344EA0[];             // vtable of PooledObject
extern char lbl_8037FE78[];             // vtable of Contact
Contact* FindContact(CStageEntity* a, CStageEntity* b, MarkPool* pool) asm("CStageEntity__TestContact");

unsigned ProtagonistList__ResolveStaticContacts(ProtagonistList* self, CProtagonist* actor, GP(PooledListChunk)* out);
void ProtagonistList__ReportContacts(ProtagonistList* self, CProtagonist* actor, PooledListChunk* contacts);
Contact* ProtagonistList__ChainContacts(ProtagonistList* self, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b);
}

// Not near enough to be updated.
static inline int IsAsleep(const CSimple* actor)
{
    int asleep = 0;
    if (actor->skipScatterUpdate || !actor->envActive) asleep = 1;
    return asleep;
}
// CProtagonist with the arguments that slots 25 and 28 get here: the first none, the second the rest of the frame.
class SteppedActor : public CActor {
public:
    SteppedActor(const TypeId& id);
    virtual void Protagonist_v24(int force);
    virtual void BeginStep();               // slot 25
    virtual void Move(F32 dt);              // slot 26
    virtual void EndStep(F32 dt);           // slot 27
    virtual void GiveUp(F32 rest);          // slot 28
};
static inline SteppedActor* Stepped(CProtagonist* actor) { return (SteppedActor*)(CActor*)actor; }
// CProtagonist::unk_188 is set while the steps of an actor are tried.
static inline void SetTrying(CProtagonist* actor, int trying) { actor->unk_188 = trying; }

// Moves every actor through the frame in steps of its own length. A step that goes too far is halved until the time of the
// contact is known to 0.01 s. An actor that still does not fit gives up the rest of the frame, and the actors after it in the
// list do not move at all in this frame.
void ProtagonistList::ActorList_v02()
{
    ActorListNode* n = head;
    while (n) {
        CProtagonist* actor = (CProtagonist*)(CActor*)n->actor;
        if (IsType(actor, kClass_Simple) && IsAsleep((CSimple*)actor)) {
            n = n->next;
            continue;
        }
        float end = gTime.dt;
        float t = 0.0f;
        float step = actor->maxStep;
        do {
            float start = t;
            t += step;
            if (t > end) t = end;
            float lo = start;
            float hi = t;
            Stepped(actor)->BeginStep();
            SetTrying(actor, 1);
            float dt;
            for (;;) {
                dt = t - start;
                actor->Protagonist_v26(dt);
                GP(PooledListChunk) contacts = 0;
                unsigned result = 0;
                if (dt > 0.0f) result = ProtagonistList__ResolveStaticContacts(this, actor, &contacts);
                if (!(result & kResolvedTooFar) && (t >= hi || (result & kResolvedAccept))) {
                    SetTrying(actor, 0);
                    if (contacts) ProtagonistList__ReportContacts(this, actor, contacts);
                    goto fits;
                }
                if (hi - lo <= 0.01f) {
                    SetTrying(actor, 0);
                    actor->Protagonist_v27(dt);
                    Stepped(actor)->GiveUp(end - t);
                    return;
                }
                if (result & kResolvedTooFar) hi = t;
                else lo = t;
                t = (lo + hi) * 0.5f;
            }
        fits:
            actor->Protagonist_v27(dt);
        } while (t < end);
        n = n->next;
    }
}

static inline void DeletePooled(PooledObject* p) { if (p) PoolDelete(p); }
// Contact with an inline destructor (Contact itself only declares its own) and its first stores in the order the code needs.
struct LocalObject {
    GP(MarkPool) pool;
    S32 prevInPool, self, end;
    GP(char) vtable;

    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    LocalObject() {}
    LocalObject(MarkPool* p) { vtable = lbl_80344EA0; pool = p; }
    ~LocalObject() { vtable = lbl_80344EA0; }
};
struct LocalContact : LocalObject {
    GP(CStageEntity) a;
    GP(CStageEntity) b;
    GP(Touch) touches;
    GP(PooledListChunk) list;
    GP(Contact) prev;
    GP(Contact) next;
    GP(Contact) chain;
    S32 owned;

    void Reset()
    {
        a = 0;
        b = 0;
        touches = 0;
        list = 0;
        prev = 0;
        next = 0;
        owned = 0;
    }
    LocalContact(MarkPool* p) : LocalObject(p)
    {
        vtable = lbl_8037FE78;
        Reset();
    }
    // For new.
    LocalContact(MarkPool* p, int)
    {
        pool = p;
        vtable = lbl_8037FE78;
        Reset();
    }
    void Clear()
    {
        while (touches) {
            Touch* t = touches;
            if (t->owned) {
                touches = t->next;
                DeletePooled(t);
            } else
                touches = t->next;
        }
    }
    ~LocalContact()
    {
        vtable = lbl_8037FE78;
        Clear();
    }
    void SetChain(Contact* c) { chain = c; }
    Contact* Chain() const { return chain; }
};
SIZE_CHECK(LocalContact, sizeof(Contact));

// The touches of a contact.
struct TouchList {
    GP(Touch) head;

    void Remove(Touch* t)
    {
        if (t->prev) t->prev->next = t->next;
        else head = t->next;
        if (t->next) t->next->prev = t->prev;
    }
    // Takes t out of another list and makes it the first one of this list, which belongs to contact.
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
static inline void SetEntities(Contact* c, CStageEntity* a, CStageEntity* b) { c->a = a; c->b = b; }
static inline Contact* NewContact(MarkPool* p)
{
    if (p) return (Contact*)(void*)new (p) LocalContact(p, 0);
    return (Contact*)(void*)new LocalContact(p, 0);
}
// PoolMark, but Release reads the node once more through a getter, which gives other code in ProtagonistList__ResolveStaticContacts.
struct StepMark : PoolMark {
    void Release()
    {
        if (node) {
            MarkPool* p = node->pool;
            if (this == p->marks) p->marks = prev;
            prev->next = next;
            if (next) next->prev = prev;
            node->~PooledObject();
            p->Free(Get());
            Clear();
        }
    }
    void Set(MarkPool* p)
    {
        Release();
        Take(p);
    }
};
// The static world and the terrain in place of the other actor of a contact.
static inline CActor* Statics() { return (CActor*)(CStageEntity*)&gCollision->statics; }
static inline CActor* Terrain() { return (CActor*)(CStageEntity*)&gCollision->terrain; }

// Lets the actor react to its contacts with the static world and the terrain, up to five times while that moves it. A contact with
// several touches is split, so that the actor gets one touch at a time. Returns the result bits and all contacts in *out.
extern "C" unsigned ProtagonistList__ResolveStaticContacts(ProtagonistList*, CProtagonist* actor, GP(PooledListChunk)* out)
{
    MarkPool* pool = &gCollision->pool;
    pool->Rewind();
    *out = CCollisionMgr::NewResult(pool);
    if (!*out) return 0;
    StepMark mark;
    unsigned result = 0;
    int i = 0;
    do {
        result &= ~kResolvedAgain;
        Contact* found = FindContact(actor, Statics(), &gCollision->pool);
        TouchList* touches;
        if (found && (touches = Touches(found))->head) {
            Contact* c;
            do {
                c = found;
                if (touches->head->next) {
                    c = NewContact(&gCollision->pool);
                    if (c) {
                        Touches(c)->Take(touches, touches->head, c, 0);
                        SetEntities(c, found->a, found->b);
                    } else {
                        c = found;
                    }
                }
                mark.Set(&gCollision->pool);
                result |= actor->Protagonist_v31(Statics(), c, 0);
                gCollision->pool.Rewind();
                mark.Release();
                if (result & kResolvedTooFar) {
                    mark.Release();
                    return result;
                }
                (*out)->Add(c, 1);
            } while (c != found);
        }
        found = FindContact(actor, Terrain(), &gCollision->pool);
        if (found) {
            mark.Set(&gCollision->pool);
            result |= actor->Protagonist_v31(Terrain(), found, 0);
            gCollision->pool.Rewind();
            mark.Release();
            if (result & kResolvedTooFar) {
                mark.Release();
                return result;
            }
            (*out)->Add(found, 1);
        }
    } while ((result & kResolvedAgain) && ++i <= 4);
    mark.Release();
    return result;
}

// Tells the actor what it touched: the terrain, then the static world.
extern "C" void ProtagonistList__ReportContacts(ProtagonistList* self, CProtagonist* actor, PooledListChunk* contacts)
{
    PoolMark mark;
    mark.Set(&gCollision->pool);
    Contact* chain = ProtagonistList__ChainContacts(self, contacts, actor, Terrain());
    if (chain) actor->Protagonist_v33(Terrain(), chain);
    chain = ProtagonistList__ChainContacts(self, contacts, actor, Statics());
    if (chain) actor->Protagonist_v33(Statics(), chain);
    mark.Release();
    mark.Release();
}

// Links the contacts of a with b through Contact::chain and returns the first, 0 if there are none.
extern "C" Contact* ProtagonistList__ChainContacts(ProtagonistList*, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b)
{
    LocalContact first(0);
    first.SetChain(0);
    Contact* last = (Contact*)(void*)&first;
    for (Contact* c = contacts->items; c; c = c->next) {
        if (a == c->a && b == c->b) {
            c->chain = 0;
            last->chain = c;
            last = c;
        }
    }
    return first.Chain();
}
