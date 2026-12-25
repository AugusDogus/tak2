// ProtagonistList: moves the protagonists that no other moving actor can reach, each one alone against the terrain and the static world.
#include "game/functions.h"
#include "game/collision.h"
#include "game/pool.h"
#include "game/rigid_body.h"
#include "game/simple.h"
#include "game/inline/protagonists.h"

// Result bits of CProtagonist::ResolveContact. The same as kContactMoved, kContactEndStep and kContactTooLate, but as constants: those are read
// from memory. Any other bits are only passed on.
enum {
    kResolvedAgain = 1,     // it was moved, so the contacts have to be found again
    kResolvedAccept = 2,    // the step ends here
    kResolvedTooFar = 4     // the step was too long
};

// Not near enough to be updated.
static inline int IsAsleep(const CSimple* actor)
{
    int asleep = 0;
    if (actor->skipScatterUpdate || !actor->envActive) asleep = 1;
    return asleep;
}
// An inline: written out, the code comes out different.
static inline void SetStepping(CProtagonist* actor, int stepping) { actor->stepping = stepping; }

// Moves every actor through the frame in steps of its own length. A step that goes too far is halved until the time of the
// contact is known to 0.01 s. An actor that still does not fit gives up the rest of the frame, and the actors after it in the
// list do not move at all in this frame.
void ProtagonistList::Advance()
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
            actor->BeginStep();
            SetStepping(actor, 1);
            float dt;
            for (;;) {
                dt = t - start;
                actor->Move(dt);
                GP(PooledListChunk) contacts = 0;
                unsigned result = 0;
                if (dt > 0.0f) result = ProtagonistList__ResolveStaticContacts(this, actor, &contacts);
                if (!(result & kResolvedTooFar) && (t >= hi || (result & kResolvedAccept))) {
                    SetStepping(actor, 0);
                    if (contacts) ProtagonistList__ReportContacts(this, actor, contacts);
                    goto fits;
                }
                if (hi - lo <= 0.01f) {
                    SetStepping(actor, 0);
                    actor->EndStep(dt);
                    actor->GiveUpStep(end - t);
                    return;
                }
                if (result & kResolvedTooFar) hi = t;
                else lo = t;
                t = (lo + hi) * 0.5f;
            }
        fits:
            actor->EndStep(dt);
        } while (t < end);
        n = n->next;
    }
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
        Contact* found = CStageEntity__TestContact(actor, Statics(), &gCollision->pool);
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
                result |= actor->ResolveContact(Statics(), c, 0);
                gCollision->pool.Rewind();
                mark.Release();
                if (result & kResolvedTooFar) {
                    mark.Release();
                    return result;
                }
                (*out)->Add(c, 1);
            } while (c != found);
        }
        found = CStageEntity__TestContact(actor, Terrain(), &gCollision->pool);
        if (found) {
            mark.Set(&gCollision->pool);
            result |= actor->ResolveContact(Terrain(), found, 0);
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
    if (chain) actor->OnTouched(Terrain(), chain);
    chain = ProtagonistList__ChainContacts(self, contacts, actor, Statics());
    if (chain) actor->OnTouched(Statics(), chain);
    mark.Release();
    mark.Release();
}

// Links the contacts of a with b through Contact::chain and returns the first, 0 if there are none.
extern "C" Contact* ProtagonistList__ChainContacts(ProtagonistList*, PooledListChunk* contacts, CStageEntity* a, CStageEntity* b)
{
    Contact first(0);
    first.SetChain(0);
    Contact* last = &first;
    for (Contact* c = contacts->items; c; c = c->next) {
        if (a == c->a && b == c->b) {
            c->chain = 0;
            last->chain = c;
            last = c;
        }
    }
    return first.Chain();
}
