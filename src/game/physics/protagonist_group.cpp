// ProtagonistNode, the place of an actor in a ProtagonistGroup with its attachments, and ProtagonistGroup, which splits the
// moving actors into subgroups that can reach each other in the frame.
#define OWNS_80242F34
#include "game/functions.h"
#include "game/actor.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/offset.h"
#include "game/pool.h"
#include "game/rigid_body.h"

// Chain of nodes while the subgroups are made, through ProtagonistNode::next and prev.
struct NodeChain;

extern "C" {
extern char lbl_803811B0[], lbl_80381240[];     // vtables of ProtagonistGroup and ProtagonistNode

ProtagonistNode* NewNode(ActorList* list, CActor* actor) asm("ActorList__Add");
int RemoveActor(ActorList* list, CActor* actor) asm("ActorList__Remove");     // 0 if the actor is not in the list
void MoveNode(ActorListNode* node, ActorList* to, ActorListNode* after) asm("ActorNode__MoveToList");
ActorListNode* InitListNode(ActorListNode* node, CActor* actor, ActorList* list) asm("ActorNode__ctor");
int IsEmpty(NodeChain* chain) asm("ProtagonistSubgroupList__IsEmpty");
ProtagonistNode* First(NodeChain* chain) asm("ProtagonistSubgroupList__First");
void OnNodeFreed(ProtagonistGroup* group, ProtagonistNode* node) asm("ProtagonistGroup__OnNodeFree");
ProtagonistSubgroup* FindUsualSubgroup(ProtagonistGroup* group, NodeChain* nodes) asm("ProtagonistGroup__FindMostUsedSubgroup");
ProtagonistSubgroup* FindSmallestSubgroup(ProtagonistGroup* group) asm("ProtagonistGroup__FindSmallestSubgroup");
void FillSubgroup(ProtagonistGroup* group, NodeChain* nodes, ProtagonistSubgroup* subgroup) asm("ProtagonistGroup__FillSubgroup");

int Attachment__SetParent(ProtagonistNode* self, CProtagonist* parent);
void Attachment__CancelPending(ProtagonistNode* self);
void Attachment__Commit(ProtagonistNode* self);
void ProtagonistGroup__ResolveAttachments(ProtagonistGroup* self);
void ProtagonistGroup__MarkPendingTree(ProtagonistGroup* self, CProtagonist* actor);
void ProtagonistGroup__CancelRings(ProtagonistGroup* self, CProtagonist* actor);
ProtagonistSubgroup* ProtagonistGroup__AddSubgroup(ProtagonistGroup* self);
void ProtagonistGroup__RemoveSubgroup(ProtagonistGroup* self, ProtagonistSubgroup* subgroup);
void ProtagonistGroup__RemoveAllSubgroups(ProtagonistGroup* self);
void ProtagonistGroup__RemoveEmptySubgroups(ProtagonistGroup* self);
int ProtagonistGroup__CollectTouching(ProtagonistGroup* self, ProtagonistNode* node, NodeChain* from, NodeChain* to);
}

inline void* operator new(unsigned, void* p) { return p; }
inline ProtagonistList::~ProtagonistList() {}

// Values of ProtagonistNode::mark.
enum { MARK_DONE = 0, MARK_HAS_PARENT = 1, MARK_NOT_VISITED = 2 };

struct NodeChain {
    GP(ProtagonistNode) head;
    GP(ProtagonistNode) tail;

    NodeChain() { head = 0; tail = 0; }
    void Add(ProtagonistNode* n)
    {
        if (n) {
            if (IsEmpty(this)) {
                tail = n;
                head = n;
                n->next = 0;
                n->prev = 0;
            } else {
                n->next = 0;
                n->prev = tail;
                tail->next = n;
                tail = n;
            }
        }
    }
    void Remove(ProtagonistNode* n)
    {
        if (n) {
            if (head == n) head = n->next;
            else n->prev->next = n->next;
            if (tail == n) tail = n->prev;
            else n->next->prev = n->prev;
            n->prev = 0;
            n->next = 0;
        }
    }
    ~NodeChain() { while (First(this)) Remove(First(this)); }
};

static inline CProtagonist* ActorOf(ActorListNode* node) { return (CProtagonist*)(CActor*)node->actor; }
static inline int HasAny(U32 a, U32 b) { int r = 1; if (!(a & b)) r = 0; return r; }
// Area that the actor can reach in this frame, set by Protagonist_v42.
static inline const RectXZ& Reach(ProtagonistNode* node) { return *(const RectXZ*)ActorOf(node)->unk_174; }
// Compares the centres of two areas along x (axis 0) or z (axis 1).
static inline int CompareCenters(const RectXZ& a, const RectXZ& b, int axis)
{
    float d;
    if (axis == 0) d = (a.minX + a.maxX) * 0.5f - (b.minX + b.maxX) * 0.5f;
    else d = (a.minZ + a.maxZ) * 0.5f - (b.minZ + b.maxZ) * 0.5f;
    if (d > 0.0001f) return 1;
    if (d < -0.0001f) return -1;
    return 0;
}

extern "C" ProtagonistNode* Attachment__Construct(ProtagonistNode* self, CActor* actor, ActorList* list)
{
    InitListNode(self, actor, list);
    self->prev = 0;
    OFF(char*, self, 0x18) = lbl_80381240;
    self->next = 0;
    self->subgroup = 0;
    self->onFree = 0;
    self->group = 0;
    self->links.parent = 0;
    self->links.prev = 0;
    self->links.next = 0;
    self->links.child = 0;
    self->pending = self->links;
    return self;
}

// Takes the actor out of the pending and the current tree. The actors on it lose their parent;
// Protagonist_v43 gives them the parent of this one.
ProtagonistNode::~ProtagonistNode()
{
    if (onFree) onFree(group, this);
    if (pending.prev) pending.prev->groupNode->pending.next = pending.next;
    else if (pending.parent) pending.parent->groupNode->pending.child = pending.next;
    if (pending.next) pending.next->groupNode->pending.prev = pending.prev;
    while (pending.child) {
        ProtagonistNode* n = pending.child->groupNode;
        pending.child = n->pending.next;
        n->pending.prev = 0;
        n->pending.next = 0;
        n->pending.parent = 0;
    }
    if (links.prev) links.prev->groupNode->links.next = links.next;
    else if (links.parent) links.parent->groupNode->links.child = links.next;
    if (links.next) links.next->groupNode->links.prev = links.prev;
    while (links.child) {
        links.child->Protagonist_v43((int)PORT_ADDR(links.parent));
        ProtagonistNode* n = links.child->groupNode;
        links.child = n->links.next;
        n->links.prev = 0;
        n->links.next = 0;
        n->links.parent = 0;
    }
}

// Attaches the actor to another one, or to none, from the next step on. Returns 0, 1 if that is so already, 3 if the parent is
// in no group. Protagonist_v40 is called when an attachment is replaced that has not taken effect yet.
int Attachment__SetParent(ProtagonistNode* self, CProtagonist* parent)
{
    if (parent && parent->groupNode == 0) return 3;
    CProtagonist* old = self->pending.parent;
    if (parent == old) return 1;
    if (old) {
        CProtagonist* prev = self->pending.prev;
        if (prev) prev->groupNode->pending.next = self->pending.next;
        else old->groupNode->pending.child = self->pending.next;
        if (self->pending.next) self->pending.next->groupNode->pending.prev = self->pending.prev;
        self->pending.prev = 0;
        self->pending.next = 0;
    }
    if (parent) {
        self->pending.next = parent->groupNode->pending.child;
        parent->groupNode->pending.child = ActorOf(self);
        if (self->pending.next) self->pending.next->groupNode->pending.prev = ActorOf(self);
    }
    if (self->links.parent != self->pending.parent) ActorOf(self)->Protagonist_v40(parent);
    self->pending.parent = parent;
    return 0;
}

// Drops the pending change of the parent.
void Attachment__CancelPending(ProtagonistNode* self) { Attachment__SetParent(self, self->links.parent); }

// The pending links take effect. Protagonist_v38 tells the actor that its parent has changed.
void Attachment__Commit(ProtagonistNode* self)
{
    CProtagonist* parent = self->pending.parent;
    int changed = 1;
    if (parent == self->links.parent) changed = 0;
    self->links = self->pending;
    if (changed) ActorOf(self)->Protagonist_v38();
}

extern "C" ProtagonistGroup* ProtagonistGroup__Construct(ProtagonistGroup* self)
{
    OFF(char*, self, 0) = lbl_803811B0;
    new (&self->nodes) NodePool<ProtagonistNode>(64, 0);
    new (&self->sweep) ProtagonistSweep;
    new (&self->others) ProtagonistList(self);
    new (&self->avatars) ProtagonistList(self);
    new (&self->subgroups) List<ProtagonistSubgroup>(0);
    new (&self->subgroupPool) NodePool<ProtagonistSubgroup>(16, 16);
    return self;
}

extern "C" void ProtagonistGroup__Destroy(ProtagonistGroup* self, int flags)
{
    self->subgroupPool.~NodePool();
    self->subgroups.~List();
    self->avatars.ProtagonistList::~ProtagonistList();
    self->others.ProtagonistList::~ProtagonistList();
    self->nodes.~NodePool();
    if (flags & 1) delete (void*)self;
}

// Empty in the release version.
extern "C" void fn_80246A68(ProtagonistGroup* self) {}

// Removes all actors.
extern "C" void ProtagonistGroup__Clear(ProtagonistGroup* self)
{
    ProtagonistGroup__RemoveAllSubgroups(self);
    ActorList__Clear(&self->others);
    ActorList__Clear(&self->avatars);
}

static inline int Contains(ActorList* list, CProtagonist* actor)
{
    for (ActorListNode* n = list->head; n; n = n->next)
        if (actor == n->actor) return 1;
    return 0;
}
static inline void Insert(ProtagonistSweep& sweep, ProtagonistNode* node)
{
    for (unsigned k = 0; k < 2; k++) {
        if (!sweep.head[k]) {
            sweep.First(node, k);
            continue;
        }
        ProtagonistNode* n = sweep.head[k];
        while (n && CompareCenters(Reach(n), Reach(node), k) > 0) n = n->nextSorted[k];
        if (!n) sweep.Append(node, k);
        else sweep.InsertBefore(n, node, k);
    }
}

// Adds an actor unless it is in the group already.
extern "C" void ProtagonistGroup__Add(ProtagonistGroup* self, CProtagonist* actor)
{
    for (ProtagonistSubgroup* g = self->subgroups.head; g; g = g->next)
        if (Contains(g, actor)) return;
    if (Contains(&self->others, actor)) return;
    if (Contains(&self->avatars, actor)) return;
    ProtagonistNode* node;
    if (HasAny(actor->category.v, kLayer08000000.v)) node = NewNode(&self->avatars, actor);
    else node = NewNode(&self->others, actor);
    node->SetOnFree(OnNodeFreed, self);
    Insert(self->sweep, node);
    actor->groupNode = node;
}

// Removes an actor.
extern "C" void ProtagonistGroup__Remove(ProtagonistGroup* self, CProtagonist* actor)
{
    actor->groupNode = 0;
    ProtagonistSubgroup* g = self->subgroups.head;
    while (g && !RemoveActor(g, actor)) g = g->next;
    if (g) return;
    if (HasAny(actor->category.v, kLayer08000000.v)) RemoveActor(&self->avatars, actor);
    else RemoveActor(&self->others, actor);
}

// Puts the pending attachments into effect. Those that form a ring are dropped: a ring is not reached from an actor
// without a parent.
void ProtagonistGroup__ResolveAttachments(ProtagonistGroup* self)
{
    ProtagonistNode* n;
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0]) n->mark = MARK_NOT_VISITED;
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0])
        if (!n->pending.parent) ProtagonistGroup__MarkPendingTree(self, ActorOf(n));
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0])
        if (!n->links.parent) ProtagonistGroup__CancelRings(self, ActorOf(n));
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0]) Attachment__Commit(n);
}

// Marks an actor, its next siblings and all that will be attached to them.
void ProtagonistGroup__MarkPendingTree(ProtagonistGroup* self, CProtagonist* actor)
{
    ProtagonistNode* n = actor->groupNode;
    n->mark = MARK_DONE;
    if (n->pending.next) ProtagonistGroup__MarkPendingTree(self, n->pending.next);
    if (n->pending.child) ProtagonistGroup__MarkPendingTree(self, n->pending.child);
}

// Walks the current tree and drops the pending change of each actor that is not marked. Protagonist_v39 tells the actor.
void ProtagonistGroup__CancelRings(ProtagonistGroup* self, CProtagonist* actor)
{
    ProtagonistNode* n = actor->groupNode;
    if (n->mark) {
        ActorOf(n)->Protagonist_v39();
        Attachment__CancelPending(n);
        ProtagonistGroup__MarkPendingTree(self, ActorOf(n));
    }
    if (n->links.next) ProtagonistGroup__CancelRings(self, n->links.next);
    if (n->links.child) ProtagonistGroup__CancelRings(self, n->links.child);
}

static inline int IsAlone(ProtagonistNode* n) { return n->links.parent == 0 && n->links.child == 0; }
// Takes a node out of its subgroup.
static inline void LeaveSubgroup(ProtagonistGroup* self, ProtagonistNode* n)
{
    if (n->subgroup) {
        if (HasAny(ActorOf(n)->category.v, kLayer08000000.v)) MoveNode(n, &self->avatars, 0);
        else MoveNode(n, &self->others, 0);
        n->subgroup = 0;
    }
}

// Makes the subgroups for a frame of dt seconds: actors that are attached to each other or whose areas of reach overlap
// come into the same one. An actor that nothing can touch is in none.
extern "C" void ProtagonistGroup__MakeSubgroups(ProtagonistGroup* self, float dt)
{
    ProtagonistGroup__ResolveAttachments(self);
    ProtagonistNode* n;
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0]) ActorOf(n)->Protagonist_v42(dt);
    // Bubble sort: the order changes little from one frame to the next.
    ProtagonistSweep& sweep = self->sweep;
    for (unsigned k = 0; k < 2; k++) {
        int sorted;
        do {
            sorted = 1;
            ProtagonistNode* m = sweep.head[k];
            while (m && m->nextSorted[k]) {
                if (CompareCenters(Reach(m), Reach(m->nextSorted[k]), k) > 0) {
                    sweep.Swap(m, k);
                    sorted = 0;
                } else {
                    m = m->nextSorted[k];
                }
            }
        } while (!sorted);
    }
    NodeChain roots;
    for (n = self->sweep.head[0]; n; n = n->nextSorted[0]) {
        int collides = 0;
        if (HasAny(n->actor->includeMask.v, kLayer1FBFFFFF.v) || HasAny(n->actor->includeLacking.v, kLayer1FBFFFFF.v)) collides = 1;
        if (!collides && IsAlone(n)) {
            n->mark = MARK_DONE;
            LeaveSubgroup(self, n);
        } else {
            if (n->links.parent == 0) {
                roots.Add(n);
                n->mark = MARK_NOT_VISITED;
            } else {
                n->mark = MARK_HAS_PARENT;
            }
        }
    }
    while ((n = roots.head) != 0) {
        NodeChain nodes;
        if (!ProtagonistGroup__CollectTouching(self, n, &roots, &nodes)) {
            LeaveSubgroup(self, n);
        } else {
            ProtagonistSubgroup* subgroup = FindUsualSubgroup(self, &nodes);
            if (!subgroup) subgroup = ProtagonistGroup__AddSubgroup(self);
            if (!subgroup) subgroup = FindSmallestSubgroup(self);
            FillSubgroup(self, &nodes, subgroup);
        }
        ProtagonistGroup__RemoveEmptySubgroups(self);
    }
}

static inline ProtagonistSubgroup* Take(NodePool<ProtagonistSubgroup>& pool) { return pool.Alloc(); }

// Adds an empty subgroup; 0 if there is no memory.
ProtagonistSubgroup* ProtagonistGroup__AddSubgroup(ProtagonistGroup* self)
{
    ProtagonistSubgroup* g = Take(self->subgroupPool);
    if (g) g = new (g) ProtagonistSubgroup(self);
    if (g) {
        self->subgroups.AddTail(g);
        g->frame = gTime.frame;
    }
    return g;
}

void ProtagonistGroup__RemoveSubgroup(ProtagonistGroup* self, ProtagonistSubgroup* subgroup)
{
    if (subgroup) {
        self->subgroups.Remove(subgroup);
        self->subgroupPool.Free(subgroup);
    }
}

void ProtagonistGroup__RemoveAllSubgroups(ProtagonistGroup* self)
{
    ProtagonistSubgroup* g = self->subgroups.head;
    while (g) {
        ProtagonistSubgroup* old = g;
        g = g->next;
        ProtagonistGroup__RemoveSubgroup(self, old);
    }
}

void ProtagonistGroup__RemoveEmptySubgroups(ProtagonistGroup* self)
{
    ProtagonistSubgroup* g = self->subgroups.head;
    while (g) {
        if (g->head) {
            g = g->next;
        } else {
            ProtagonistSubgroup* old = g;
            g = g->next;
            ProtagonistGroup__RemoveSubgroup(self, old);
        }
    }
}

// Each of the two wants to collide with the other.
static inline int CanCollide(CProtagonist* a, CProtagonist* b)
{
    int r = 0;
    if ((HasAny(a->includeMask.v, b->category.v) || HasAny(a->includeLacking.v, ~b->category.v)) &&
        !HasAny(a->excludeMask.v, b->category.v) && !HasAny(a->excludeLacking.v, ~b->category.v) &&
        (HasAny(b->includeMask.v, a->category.v) || HasAny(b->includeLacking.v, ~a->category.v)) &&
        !HasAny(b->excludeMask.v, a->category.v) && !HasAny(b->excludeLacking.v, ~a->category.v)) r = 1;
    return r;
}
// Compares two areas on the other axis than the one that is walked.
static inline int OverlapAcross(const RectXZ& a, const RectXZ& b, int axis)
{
    if (axis == 0) return a.maxZ >= b.minZ && a.minZ <= b.maxZ;
    else return a.maxX >= b.minX && a.minX <= b.maxX;
}
static inline int ReachesAcross(ProtagonistNode* n, ProtagonistNode* other, int axis)
{
    if (!other) return 0;
    return OverlapAcross(Reach(n), Reach(other), axis);
}

// Moves a node and all that it can touch, directly or through others, from one chain to the other. What is attached to the
// actor counts as touched. An actor with a parent is in no chain, it only leads on to its next sibling.
// Returns 0 if nothing else was found.
int ProtagonistGroup__CollectTouching(ProtagonistGroup* self, ProtagonistNode* node, NodeChain* from, NodeChain* to)
{
#define VISIT(n) { found = 1; ProtagonistGroup__CollectTouching(self, n, from, to); }
    int found = 0;
    ProtagonistNode* n;
    if (node->mark != MARK_HAS_PARENT) {
        from->Remove(node);
        to->Add(node);
    } else {
        if (node->links.next) {
            n = node->links.next->groupNode;
            if (n->mark) {
                node->mark = MARK_DONE;
                VISIT(n)
            }
        }
    }
    node->mark = MARK_DONE;
    if (node->links.child) {
        n = node->links.child->groupNode;
        if (n->mark) VISIT(n)
    }
    CProtagonist* actor = ActorOf(node);
    // Each sorted list is left at the first area that lies beyond this one. (As for loops these give other code.)
    n = node->nextSorted[0];
    if (n) do {
        if (Reach(node).maxX <= Reach(n).minX) break;
        if (n->mark && CanCollide(actor, ActorOf(n)) && ReachesAcross(node, n, 0)) VISIT(n)
        n = n->nextSorted[0];
    } while (n);
    n = node->nextSorted[1];
    if (n) do {
        if (Reach(node).maxZ <= Reach(n).minZ) break;
        if (n->mark && CanCollide(actor, ActorOf(n)) && ReachesAcross(node, n, 1)) VISIT(n)
        n = n->nextSorted[1];
    } while (n);
    n = node->prevSorted[0];
    if (n) do {
        if (Reach(node).minX >= Reach(n).maxX) break;
        if (n->mark && CanCollide(actor, ActorOf(n)) && ReachesAcross(node, n, 0)) VISIT(n)
        n = n->prevSorted[0];
    } while (n);
    n = node->prevSorted[1];
    if (n) do {
        if (Reach(node).minZ >= Reach(n).maxZ) break;
        if (n->mark && CanCollide(actor, ActorOf(n)) && ReachesAcross(node, n, 1)) VISIT(n)
        n = n->prevSorted[1];
    } while (n);
    return found;
#undef VISIT
}
