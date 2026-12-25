// Lists of actors: ActorList with the updates it runs on its actors, and ActorListNode, the place of an actor in a list.
#include "game/functions.h"
#include "game/actor.h"
#include "game/engine.h"
#include "game/inline/timing_bars.h"

static inline void DeleteIfUnlisted(CActor* actor)
{
    int unlisted = 0;
    if (actor->deleteWhenUnlisted) unlisted = actor->listNodes == 0;
    if (unlisted) delete actor;
}

// Frees all nodes, and the actors that are in no other list and want to be deleted then.
static inline void Clear(ActorList* list)
{
    while (list->head) {
        ActorListOwner* owner = list->owner;
        ActorListNode* node = list->head;
        CActor* actor = node->actor;
        owner->FreeNode(node);
        DeleteIfUnlisted(actor);
    }
}

// Takes a node out of the list of the nodes of its actor.
static inline void UnlinkFromActor(ActorListNode* node)
{
    if (node->prevOfActor) node->prevOfActor->nextOfActor = node->nextOfActor;
    else node->actor->listNodes = node->nextOfActor;
    if (node->nextOfActor) node->nextOfActor->prevOfActor = node->prevOfActor;
}

// Takes a node out of its actor list.
static inline void UnlinkFromList(ActorListNode* node)
{
    if (node->prev) node->prev->next = node->next;
    else node->list->head = node->next;
    if (node->next) node->next->prev = node->prev;
}

ActorList::ActorList(ActorListOwner* o)
{
    owner = o;
    head = 0;
}

ActorList::~ActorList() { Clear(this); }

// Adds an actor and returns its node.
extern "C" ActorListNode* ActorList__Add(ActorList* self, CActor* actor)
{
    return self->owner->CreateNode(actor, self);
}

// Removes an actor, and deletes it if this was its last list and it wants that. Returns 0 if it is not in the list.
extern "C" int ActorList__Remove(ActorList* self, CActor* actor)
{
    for (ActorListNode* node = self->head; node; node = node->next) {
        if (actor == node->actor) {
            self->owner->FreeNode(node);
            DeleteIfUnlisted(actor);
            return 1;
        }
    }
    return 0;
}

// Moves an actor to the list to, or removes it like ActorList__Remove if to is 0. Returns 0 if it is not in this list.
// The node is kept when both lists have the same owner.
extern "C" int ActorList__MoveTo(ActorList* self, CActor* actor, ActorList* to)
{
    for (ActorListNode* node = self->head; node; node = node->next) {
        if (actor == node->actor) {
            if (!to) {
                self->owner->FreeNode(node);
                DeleteIfUnlisted(actor);
            } else {
                ActorListOwner* owner = self->owner;
                if (to->owner != owner) {
                    owner->FreeNode(node);
                    ActorList__Add(to, actor);
                } else {
                    ActorNode__MoveToList(node, to, 0);
                }
            }
            return 1;
        }
    }
    return 0;
}

extern "C" void ActorList__Clear(ActorList* self) { Clear(self); }

void ActorList::BeginFrame()
{
    for (ActorListNode* node = head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active) actor->PreUpdate();
    }
}

// Moves the active actors by the time of the frame, in steps of at most CActor::maxStep.
void ActorList::Advance()
{
    for (ActorListNode* node = head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active) {
            float dt = gTime.dt;
            float maxStep = actor->maxStep;
            float t = 0.0f;
            do {
                float step = dt - t;
                if (step > maxStep) step = maxStep;
                actor->Step(step);
                t += maxStep;
            } while (t < dt);
        }
    }
}

// The bars of the display "Cast Timings". Retail's linker dropped the function; its code is a guess.
extern "C" const char* CastTimings__Dropped1(const TimingBar** bars, int* count)
{
    static const TimingBar kBars[] = {
        { "Update       ", 1, 7, 1 },
        { "Find Tick  ", 1, 7, 1 },
        { "Control    ", 1, 7, 1 },
        { "Prep       ", 1, 7, 1 },
        { "Influence  ", 1, 7, 1 },
        { "Attempt    ", 1, 7, 1 },
        { "Resolve    ", 1, 7, 1 },
        { "Detect   ", 1, 7, 1 },
        { "Body   ", 1, 7, 1 },
        { "Terrain", 1, 7, 1 },
        { "Retry  ", 1, 7, 1 },
        { "Failure  ", 1, 7, 1 },
        { "Accept   ", 1, 7, 1 },
        { "Respond  ", 1, 7, 1 },
        { "End Frame  ", 1, 7, 1 },
    };
    *bars = kBars;
    *count = sizeof(kBars) / sizeof(kBars[0]);
    return "Cast Timings";
}

void ActorList::EndFrame()
{
    for (ActorListNode* node = head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active) actor->PostUpdate();
    }
}

// Unlike the other updates, this one includes the actors that are not active.
void ActorList::UpdateModels()
{
    for (ActorListNode* node = head; node; node = node->next) node->actor->UpdateModel();
}

// Deletes the actors that are marked for death and that nothing holds.
extern "C" void ActorList__DeleteDying(ActorList* self)
{
    ActorListNode* node = self->head;
    while (node) {
        CActor* actor = node->actor;
        int dead = 0;
        node = node->next;
        if (actor->dying && actor->holdCount <= 0) dead = 1;
        if (dead) delete actor;
    }
}

// Takes an actor out of all lists. Does not delete it.
extern "C" void CActor__RemoveFromLists(CActor* actor)
{
    while (actor->listNodes) {
        ActorListNode* node = actor->listNodes;
        node->list->owner->FreeNode(node);
    }
}

extern "C" int ActorList__GetCount(ActorList* self)
{
    int count = 0;
    for (ActorListNode* node = self->head; node; node = node->next) count++;
    return count;
}

// Puts the node at the front of both lists.
ActorListNode::ActorListNode(CActor* a, ActorList* l)
{
    actor = a;
    prevOfActor = 0;
    nextOfActor = a->listNodes;
    if (nextOfActor) nextOfActor->prevOfActor = this;
    actor->listNodes = this;
    list = l;
    prev = 0;
    next = l->head;
    if (next) next->prev = this;
    list->head = this;
}

ActorListNode::~ActorListNode()
{
    UnlinkFromActor(this);
    UnlinkFromList(this);
}

// Moves a node to a list, behind the node after or to the front if after is 0.
extern "C" void ActorNode__MoveToList(ActorListNode* self, ActorList* list, ActorListNode* after)
{
    UnlinkFromActor(self);
    UnlinkFromList(self);
    self->prevOfActor = 0;
    self->nextOfActor = self->actor->listNodes;
    if (self->nextOfActor) self->nextOfActor->prevOfActor = self;
    self->actor->listNodes = self;
    self->list = list;
    self->prev = after;
    if (!after) {
        self->next = list->head;
        list->head = self;
    } else {
        self->next = after->next;
        after->next = self;
    }
    if (self->next) self->next->prev = self;
}

// Moves a node inside its list, behind the node after or to the front if after is 0.
extern "C" void ActorNode__InsertAfter(ActorListNode* self, ActorListNode* after)
{
    UnlinkFromList(self);
    self->prev = after;
    if (!after) {
        ActorList* list = self->list;
        self->next = list->head;
        list->head = self;
    } else {
        self->next = after->next;
        after->next = self;
    }
    if (self->next) self->next->prev = self;
}

// Nothing uses the object of this class, whose name is a guess.
struct ActorListState {
    S32 value;
    ActorListState();
};
static ActorListState gActorListState;
ActorListState::ActorListState() { value = 0; }
