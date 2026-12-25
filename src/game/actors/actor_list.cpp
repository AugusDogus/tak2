// Lists of actors: ActorList with the updates it runs on its actors, and ActorListNode, the place of an actor in a list.
#define OWNS_8023DC40
#include "game/functions.h"
#include "game/actor.h"
#include "game/engine.h"

extern "C" {
ActorListNode* ActorList__Add(ActorList* self, CActor* actor);
void ActorNode__MoveToList(ActorListNode* self, ActorList* list, ActorListNode* after);
}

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
        owner->ActorListOwner_v01(node);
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
    return self->owner->ActorListOwner_v00(actor, self);
}

// Removes an actor, and deletes it if this was its last list and it wants that. Returns 0 if it is not in the list.
extern "C" int ActorList__Remove(ActorList* self, CActor* actor)
{
    for (ActorListNode* node = self->head; node; node = node->next) {
        if (actor == node->actor) {
            self->owner->ActorListOwner_v01(node);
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
                self->owner->ActorListOwner_v01(node);
                DeleteIfUnlisted(actor);
            } else {
                ActorListOwner* owner = self->owner;
                if (to->owner != owner) {
                    owner->ActorListOwner_v01(node);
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

void ActorList::ActorList_v01()
{
    for (ActorListNode* node = head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active) actor->Actor_v14();
    }
}

// Moves the active actors by the time of the frame, in steps of at most CActor::maxStep.
void ActorList::ActorList_v02()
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
                actor->Actor_v15(step);
                t += maxStep;
            } while (t < dt);
        }
    }
}

void ActorList::ActorList_v03()
{
    for (ActorListNode* node = head; node; node = node->next) {
        CActor* actor = node->actor;
        if (actor->active) actor->Actor_v16();
    }
}

// Unlike the other updates, this one includes the actors that are not active.
void ActorList::ActorList_v04()
{
    for (ActorListNode* node = head; node; node = node->next) node->actor->Actor_v12();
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
        node->list->owner->ActorListOwner_v01(node);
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

// Constructor of the static object lbl_80405FE4, which nothing else uses.
extern "C" void fn_8023E708(S32* self) { *self = 0; }
