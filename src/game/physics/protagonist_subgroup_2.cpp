// ProtagonistSubgroup: moves actors that can reach each other in common time steps, and resolves the contacts among them and with the static world.
#define OWNS_80242F34
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/vtab.h"

extern "C" {
// Bits of CProtagonist::pushHint.
extern const U32 lbl_8040706C, lbl_80407070;
#define kPushImpotent lbl_8040706C      // 1: is resolved last and gives way to the others
#define kPushJuggernaut lbl_80407070    // 2: is resolved first, the others give way
// Result bits of Protagonist_v30 and Protagonist_v31.
extern const U32 lbl_80407084, lbl_80407088, lbl_8040708C, lbl_80407090;
#define kResultNone lbl_80407084        // 0
#define kResultMoved lbl_80407088       // 1: the actor was pushed out of the contact
#define kResultEndStep lbl_8040708C     // 2: the time step ends here
#define kResultTooLate lbl_80407090     // 4: the step must be repeated with a shorter time

extern char lbl_80344EA0[], lbl_8037FE78[];     // vtables of PooledObject and Contact

// Tests two entities; the contact lives in the pool, 0 if they do not touch.
Contact* TestEntities(CStageEntity* a, CStageEntity* b, MarkPool* pool) asm("CStageEntity__TestContact");
void MoveNode(ActorListNode* node, ActorList* to, ActorListNode* after) asm("ActorNode__MoveToList");

int ProtagonistSubgroup__ResolveContacts(ProtagonistSubgroup* self, GP(PooledListChunk)* out);
unsigned ProtagonistSubgroup__CollideWithSettled(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node);
unsigned ProtagonistSubgroup__CollideWithMoved(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node);
unsigned ProtagonistSubgroup__CollideAndCollectMoved(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node,
    ActorList* moved);
unsigned ProtagonistSubgroup__CollideImpotent(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node);
void ProtagonistSubgroup__NotifyContacts(ProtagonistSubgroup* self, PooledListChunk* contacts);
Contact* ProtagonistSubgroup__ChainPairContacts(ProtagonistSubgroup* self, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b);
Contact* ProtagonistSubgroup__ChainContacts(ProtagonistSubgroup* self, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b);
}

// CProtagonist with the parameters that the subgroup passes: no time to slot 25, the rest of the frame to slot 28.
struct SteppedActor {
    char pad[0x30];
    VS8(a) VS8(b) VS8(c) VS1(d)
    virtual void Begin();
    VS2(e)
    virtual void SkipRest(float dt);
};

static inline CProtagonist* ActorOf(ActorListNode* node) { return (CProtagonist*)(CActor*)node->actor; }
static inline int HasAny(U32 a, U32 b) { int r = 1; if (!(a & b)) r = 0; return r; }

// Moves the actors by the frame time, in steps of the smallest maxStep. If a contact asks for a shorter step, its time is
// searched by bisection. If no time is accepted before the interval is down to 0.01 s, the actors stay there, and
// Protagonist_v28 gets the rest of the frame.
void ProtagonistSubgroup::ActorList_v02()
{
    ActorListNode* n;
    float step = 100.0f;
    for (n = head; n; n = n->next) {
        float s = n->actor->maxStep;
        if (s < step) step = s;
    }
    float t = 0.0f;
    float end = gTime.dt;
    do {
        float start = t;
        t += step;
        if (t > end) t = end;
        for (n = head; n; n = n->next) {
            CProtagonist* actor = ActorOf(n);
            ((SteppedActor*)actor)->Begin();
            actor->unk_188 = 1;
        }
        float lo = start;
        float hi = t;
        float dt;
        for (;;) {
            dt = t - start;
            for (n = head; n; n = n->next) ActorOf(n)->Protagonist_v26(dt);
            PooledListChunk* contacts = 0;
            int result = 0;
            if (dt > 0.0f) result = ProtagonistSubgroup__ResolveContacts(this, &contacts);
            if ((result == 0 && t >= hi) || result == 1) {
                for (n = head; n; n = n->next) ActorOf(n)->unk_188 = 0;
                if (contacts) ProtagonistSubgroup__NotifyContacts(this, contacts);
                break;
            }
            if (hi - lo <= 0.01f) {
                float rest = end - t;
                for (n = head; n; n = n->next) ActorOf(n)->unk_188 = 0;
                for (n = head; n; n = n->next) ActorOf(n)->Protagonist_v27(dt);
                for (n = head; n; n = n->next) ((SteppedActor*)ActorOf(n))->SkipRest(rest);
                return;
            }
            if (result == 2) hi = t;
            else lo = t;
            t = (lo + hi) * 0.5f;
        }
        for (n = head; n; n = n->next) ActorOf(n)->Protagonist_v27(dt);
    } while (t < end);
}

// Resolves the contacts of all pairs. Impotent actors come last, juggernauts first; the others are tested until nobody is
// moved any more, at most five times. The contacts go into the new list *out, which is 0 if there are none.
// Returns 2 if the step was too long, 1 if it ends with these contacts, else 0.
int ProtagonistSubgroup__ResolveContacts(ProtagonistSubgroup* self, GP(PooledListChunk)* out)
{
    gCollision->pool.Rewind();
    *out = CCollisionMgr::NewResult(&gCollision->pool);
    if (!*out) return 0;
    ActorList impotent(self->owner);
    ActorList settled(self->owner);
    ActorList moving(self->owner);
    ActorList done(self->owner);
    ActorList moved(self->owner);
    ActorList parked(self->owner);
    ActorListNode* n;
    for (n = self->head; n; n = n->next) {
        CProtagonist* actor = ActorOf(n);
        if (actor->pushHint & kPushImpotent) ActorList__Add(&impotent, actor);
        else if (actor->pushHint & kPushJuggernaut) ActorList__Add(&settled, actor);
        else ActorList__Add(&moving, actor);
    }
    unsigned result = kResultNone;
    n = 0;
    while ((n = settled.Next(n)) != 0) {
        result |= ProtagonistSubgroup__CollideWithSettled(self, out, ActorOf(n), &settled, n);
        if (result & kResultTooLate) return 2;
    }
    int pass;
    for (pass = 0; pass <= 4; pass++) {
        for (n = moving.head; n;) {
            CProtagonist* actor = ActorOf(n);
            result &= ~kResultMoved;
            result |= ProtagonistSubgroup__CollideWithSettled(self, out, actor, &settled, 0);
            if (result & kResultTooLate) return 2;
            result |= ProtagonistSubgroup__CollideWithMoved(self, out, actor, &moved, 0);
            if (result & kResultTooLate) return 2;
            result |= ProtagonistSubgroup__CollideAndCollectMoved(self, out, actor, &parked, 0, &moved);
            if (result & kResultTooLate) return 2;
            result |= ProtagonistSubgroup__CollideAndCollectMoved(self, out, actor, &moving, n, &moved);
            if (result & kResultTooLate) return 2;
            if (result & kResultMoved) {
                n = n->next;
            } else {
                ActorListNode* next = n->next;
                MoveNode(n, &done, 0);
                n = next;
            }
        }
        for (n = moved.head; n; n = moved.head) {
            CProtagonist* actor = ActorOf(n);
            result |= ProtagonistSubgroup__CollideWithSettled(self, out, actor, &settled, 0);
            if (result & kResultTooLate) return 2;
            result |= ProtagonistSubgroup__CollideWithMoved(self, out, actor, &moved, n);
            if (result & kResultTooLate) return 2;
            result |= ProtagonistSubgroup__CollideAndCollectMoved(self, out, actor, &parked, 0, &moved);
            if (result & kResultTooLate) return 2;
            MoveNode(n, &moving, 0);
        }
        if (!moving.head) break;
        for (n = done.head; n; n = done.head) MoveNode(n, &parked, 0);
    }
    if (pass > 4) {
        n = 0;
        while ((n = moving.Next(n)) != 0) {
            result |= ProtagonistSubgroup__CollideWithSettled(self, out, ActorOf(n), &settled, 0);
            if (result & kResultTooLate) return 2;
        }
    }
    while ((n = done.head) != 0) MoveNode(n, &settled, 0);
    while ((n = moving.head) != 0) MoveNode(n, &settled, 0);
    while ((n = parked.head) != 0) MoveNode(n, &settled, 0);
    n = 0;
    while ((n = impotent.Next(n)) != 0) {
        CProtagonist* actor = ActorOf(n);
        for (pass = 0; pass <= 4; pass++) {
            result &= ~kResultMoved;
            result |= ProtagonistSubgroup__CollideWithSettled(self, out, actor, &settled, 0);
            if (result & kResultTooLate) return 2;
            if (!(result & kResultMoved)) break;
        }
    }
    while ((n = impotent.Next(n)) != 0) {
        result |= ProtagonistSubgroup__CollideImpotent(self, out, ActorOf(n), &impotent, n);
        if (result & kResultTooLate) return 2;
    }
    if (!(*out)->items) {
        if (*out) PoolDelete(*out);
        *out = 0;
        return 0;
    }
    return HasAny(result, kResultEndStep);
}

// Contact with inline constructors and destructors: the original has those of Contact and PooledObject inlined here, which
// the headers do not define.
struct InlineContactBase {
    GP(MarkPool) pool;
    S32 prev, self, end;
    GP(char) vtable;            // 0x10
    InlineContactBase(MarkPool* p) { vtable = lbl_80344EA0; pool = p; }
    ~InlineContactBase() { vtable = lbl_80344EA0; }
};
struct InlineContact : InlineContactBase {
    GP(CStageEntity) a;
    GP(CStageEntity) b;
    GP(Touch) touches;          // 0x1C
    GP(PooledListChunk) list;
    GP(Contact) prevContact;
    GP(Contact) next;           // 0x28
    GP(Contact) chain;
    S32 owned;                  // 0x30

    InlineContact(MarkPool* p) : InlineContactBase(p)
    {
        vtable = lbl_8037FE78;
        a = 0;
        b = 0;
        touches = 0;
        list = 0;
        prevContact = 0;
        next = 0;
        owned = 0;
    }
    void* operator new(unsigned n) { return ::operator new(n); }
    void* operator new(unsigned n, MarkPool* p) throw() { return p->Alloc(n); }
    void SetChain(Contact* c) { chain = c; }
    Contact* Chain() const { return chain; }
    void DeleteTouches()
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
    ~InlineContact()
    {
        vtable = lbl_8037FE78;
        DeleteTouches();
    }
};
SIZE_CHECK(InlineContact, sizeof(Contact));

static inline Contact* NewContact(MarkPool* p)
{
    if (p) return (Contact*)new (p) InlineContact(p);
    return (Contact*)new InlineContact(p);
}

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
static inline void SetEntities(Contact* c, CStageEntity* a, CStageEntity* b) { c->a = a; c->b = b; }

// Resolves the contacts of an actor with the actors of a list (those after node, all if it is 0), then with the static
// boxes, one touch at a time, and with the terrain. Both sides of a pair react by themselves.
unsigned ProtagonistSubgroup__CollideWithSettled(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node)
{
    PoolMark mark;
    unsigned result = kResultNone;
    Contact* contact;
    while ((node = others->Next(node)) != 0) {
        CProtagonist* other = ActorOf(node);
        contact = TestEntities(actor, other, &gCollision->pool);
        if (contact) {
            mark.Set(&gCollision->pool);
            unsigned mine = actor->Protagonist_v31(other, contact, 0);
            result |= mine;
            unsigned theirs = other->Protagonist_v31(actor, contact, HasAny(mine, kResultMoved));
            gCollision->pool.Rewind();
            mark.Release();
            result |= theirs;
            if (result & kResultTooLate) {
                mark.Release();
                return result;
            }
            (*out)->Add(contact, 1);
        }
    }
    contact = TestEntities(actor, &gCollision->statics, &gCollision->pool);
    TouchList* touches;
    if (contact && (touches = Touches(contact))->head) {
        Contact* part;
        do {
            part = contact;
            if (touches->head->next) {
                part = NewContact(&gCollision->pool);
                if (part) {
                    Touches(part)->Take(touches, touches->head, part, 0);
                    SetEntities(part, contact->a, contact->b);
                } else {
                    part = contact;
                }
            }
            mark.Set(&gCollision->pool);
            result |= actor->Protagonist_v31((CActor*)(CStageEntity*)&gCollision->statics, part, 0);
            gCollision->pool.Rewind();
            mark.Release();
            if (result & kResultTooLate) {
                mark.Release();
                return result;
            }
            (*out)->Add(part, 1);
        } while (part != contact);
    }
    contact = TestEntities(actor, &gCollision->terrain, &gCollision->pool);
    if (contact) {
        mark.Set(&gCollision->pool);
        result |= actor->Protagonist_v31((CActor*)(CStageEntity*)&gCollision->terrain, contact, 0);
        gCollision->pool.Rewind();
        mark.Release();
        if (result & kResultTooLate) {
            mark.Release();
            return result;
        }
        (*out)->Add(contact, 1);
    }
    mark.Release();
    return result;
}

// Resolves the contacts of an actor with those of a list. Protagonist_v30 of either side may settle a pair for both.
// That the other one was moved is not reported.
unsigned ProtagonistSubgroup__CollideWithMoved(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node)
{
    PoolMark mark;
    unsigned result = kResultNone;
    while ((node = others->Next(node)) != 0) {
        CProtagonist* other = ActorOf(node);
        Contact* contact = TestEntities(actor, other, &gCollision->pool);
        if (contact) {
            mark.Set(&gCollision->pool);
            U32 mine;
            U32 theirs;
            if (!actor->Protagonist_v30(other, contact, &mine, &theirs) && !other->Protagonist_v30(actor, contact, &theirs, &mine)) {
                mine = actor->Protagonist_v31(other, contact, 0);
                theirs = other->Protagonist_v31(actor, contact, HasAny(mine, kResultMoved));
            }
            gCollision->pool.Rewind();
            mark.Release();
            result |= mine | (theirs & ~kResultMoved);
            if (result & kResultTooLate) {
                mark.Release();
                return result;
            }
            (*out)->Add(contact, 1);
        }
    }
    mark.Release();
    return result;
}

// The same, and the others that were moved go to the list `moved`.
unsigned ProtagonistSubgroup__CollideAndCollectMoved(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node,
    ActorList* moved)
{
    PoolMark mark;
    unsigned result = kResultNone;
    node = others->Next(node);
    while (node) {
        CProtagonist* other = ActorOf(node);
        ActorListNode* next = node->next;
        Contact* contact = TestEntities(actor, other, &gCollision->pool);
        if (contact) {
            mark.Set(&gCollision->pool);
            U32 mine;
            U32 theirs;
            if (!actor->Protagonist_v30(other, contact, &mine, &theirs) && !other->Protagonist_v30(actor, contact, &theirs, &mine)) {
                mine = actor->Protagonist_v31(other, contact, 0);
                theirs = other->Protagonist_v31(actor, contact, HasAny(mine, kResultMoved));
            }
            gCollision->pool.Rewind();
            mark.Release();
            unsigned r = theirs;
            unsigned movedBit = kResultMoved;
            if (r & movedBit) MoveNode(node, moved, 0);
            result |= mine | (theirs & ~movedBit);
            if (result & kResultTooLate) {
                mark.Release();
                return result;
            }
            (*out)->Add(contact, 1);
        }
        node = next;
    }
    mark.Release();
    return result;
}

// Contacts among impotent actors: neither side is told that the other one was moved.
unsigned ProtagonistSubgroup__CollideImpotent(ProtagonistSubgroup* self, GP(PooledListChunk)* out, CProtagonist* actor, ActorList* others, ActorListNode* node)
{
    unsigned result = kResultNone;
    PoolMark mark;
    while ((node = others->Next(node)) != 0) {
        CProtagonist* other = ActorOf(node);
        Contact* contact = TestEntities(actor, other, &gCollision->pool);
        if (contact) {
            mark.Set(&gCollision->pool);
            unsigned r = actor->Protagonist_v31(other, contact, 0);
            r |= other->Protagonist_v31(actor, contact, 0);
            result |= r;
            gCollision->pool.Rewind();
            mark.Release();
            if (result & kResultTooLate) {
                mark.Release();
                return result;
            }
            (*out)->Add(contact, 1);
        }
    }
    mark.Release();
    return result;
}

// Tells the actors what they touched in the step: the terrain, the static boxes and each other (Protagonist_v33),
// unless Protagonist_v32 of either side takes care of the pair.
void ProtagonistSubgroup__NotifyContacts(ProtagonistSubgroup* self, PooledListChunk* contacts)
{
    PoolMark mark;
    mark.Set(&gCollision->pool);
    for (ActorListNode* n = self->head; n; n = n->next) {
        CProtagonist* actor = ActorOf(n);
        Contact* contact = ProtagonistSubgroup__ChainContacts(self, contacts, actor, &gCollision->terrain);
        if (contact) actor->Protagonist_v33((CActor*)(CStageEntity*)&gCollision->terrain, contact);
        contact = ProtagonistSubgroup__ChainContacts(self, contacts, actor, &gCollision->statics);
        if (contact) actor->Protagonist_v33((CActor*)(CStageEntity*)&gCollision->statics, contact);
        for (ActorListNode* m = n->next; m; m = m->next) {
            CProtagonist* other = ActorOf(m);
            contact = ProtagonistSubgroup__ChainPairContacts(self, contacts, actor, other);
            if (contact && !actor->Protagonist_v32(other, contact) && !other->Protagonist_v32(actor, contact)) {
                actor->Protagonist_v33(other, contact);
                other->Protagonist_v33(actor, contact);
            }
        }
    }
    mark.Release();
    mark.Release();
}

// Links all contacts of a and b, in either order, through Contact::chain; returns the first.
Contact* ProtagonistSubgroup__ChainPairContacts(ProtagonistSubgroup* self, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b)
{
    InlineContact first(0);
    first.SetChain(0);
    Contact* last = (Contact*)&first;
    for (Contact* c = contacts->items; c; c = c->next) {
        if ((a == c->a && b == c->b) || (a == c->b && b == c->a)) {
            c->chain = 0;
            last->chain = c;
            last = c;
        }
    }
    return first.Chain();
}

// The same for contacts of a with b in this order only.
Contact* ProtagonistSubgroup__ChainContacts(ProtagonistSubgroup* self, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b)
{
    InlineContact first(0);
    first.SetChain(0);
    Contact* last = (Contact*)&first;
    for (Contact* c = contacts->items; c; c = c->next) {
        if (a == c->a && b == c->b) {
            c->chain = 0;
            last->chain = c;
            last = c;
        }
    }
    return first.Chain();
}
