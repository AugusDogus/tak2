// Which subgroup of a ProtagonistGroup the actors that can reach each other join, and the order in which it moves them.
#include "game/functions.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/rigid_body.h"
#include "game/surface_map.h"
#include "game/surface_types.h"

// How many nodes of a queue were in a subgroup before.
struct SubgroupVotes {
    GP(ProtagonistSubgroup) subgroup;
    U32 count;
};

enum { kMaxCandidates = 32 };

static inline int IsAvatar(const CActor* actor)
{
    int avatar = 1;
    if (!(actor->category.v & kLayerAvatars.v)) avatar = 0;
    return avatar;
}

// Moves a node into the subgroup, behind the node *last, and makes it the last one.
static inline void Place(ProtagonistNode* node, ProtagonistSubgroup* subgroup, GP(ProtagonistNode)* last)
{
    if (node->subgroup != subgroup) {
        ActorNode__MoveToList(node, subgroup, *last);
        node->subgroup = subgroup;
    } else if (node->ActorListNode::prev != *last) {
        ActorNode__InsertAfter(node, *last);
    }
    *last = node;
}

// Of the subgroups that are not used in this frame yet, the one that most nodes of the queue were in, which is used now; 0 if there is none.
extern "C" ProtagonistSubgroup* ProtagonistGroup__FindMostUsedSubgroup(ProtagonistGroup* self, ProtagonistQueue* queue)
{
    int frame = gTime.frame;
    unsigned count = 0;
    SubgroupVotes votes[kMaxCandidates];
    for (ProtagonistNode* node = queue->head; node; node = node->next) {
        if (node->subgroup && node->subgroup->frame != frame) {
            unsigned i;
            for (i = 0; i < count; i++)
                if (votes[i].subgroup == node->subgroup) break;
            if (i < count) {
                votes[i].count++;
            } else if (count < kMaxCandidates) {
                votes[count].subgroup = node->subgroup;
                votes[count].count = 1;
                count++;
            }
        }
    }
    if (count == 0) return 0;
    unsigned best = 0;
    for (unsigned i = 1; i < count; i++)
        if (votes[i].count > votes[best].count) best = i;
    votes[best].subgroup->frame = frame;
    return votes[best].subgroup;
}

// The subgroup with the fewest actors, 0 if there are no subgroups.
extern "C" ProtagonistSubgroup* ProtagonistGroup__FindSmallestSubgroup(ProtagonistGroup* self)
{
    ProtagonistSubgroup* best = self->subgroups.head;
    ProtagonistSubgroup* result = 0;
    if (best) {
        unsigned least = ActorList__GetCount(best);
        for (ProtagonistSubgroup* subgroup = best->next; subgroup; subgroup = subgroup->next) {
            unsigned count = ActorList__GetCount(subgroup);
            if (count < least) {
                least = count;
                best = subgroup;
            }
        }
        result = best;
    }
    return result;
}

extern "C" void ProtagonistGroup__RemoveFromSweep(ProtagonistGroup* self, ProtagonistNode* node) { self->sweep.Remove(node); }

// ProtagonistNode::onFree of the nodes of a group.
extern "C" void ProtagonistGroup__OnNodeFree(ProtagonistGroup* self, ProtagonistNode* node)
{
    ProtagonistGroup__RemoveFromSweep(self, node);
}

// Moves the nodes of the queue, and all that is attached to them, into the subgroup. An actor comes after the one it is
// attached to. Avatars come last, except those that carry something that is not an avatar.
extern "C" void ProtagonistGroup__FillSubgroup(ProtagonistGroup* self, ProtagonistQueue* queue, ProtagonistSubgroup* subgroup)
{
    ProtagonistQueue avatars;
    GP(ProtagonistNode) last = 0;
    ProtagonistNode* node;
    while ((node = queue->Pop()) != 0) {
        if (IsAvatar(node->actor)) {
            avatars.Add(node);
        } else {
            Place(node, subgroup, &last);
            if (node->links.child) ProtagonistGroup__PlaceAttached(self, node->links.child, &last, subgroup, &avatars);
        }
    }
    node = avatars.head;
    while (node) {
        if (node->links.child
            && ProtagonistGroup__PlaceAvatarBranch(self, (CProtagonist*)node->actor, node->links.child, &last, subgroup, &avatars)) {
            ProtagonistNode* placed = node;
            node = avatars.Next(node);
            avatars.Remove(placed);
        } else {
            node = avatars.Next(node);
        }
    }
    while ((node = avatars.Pop()) != 0) {
        Place(node, subgroup, &last);
        if (node->links.child) ProtagonistGroup__PlaceAll(self, node->links.child, &last, subgroup);
    }
}

// Places an actor, its next siblings and all that is attached to them. Avatars are put in the queue instead.
extern "C" void ProtagonistGroup__PlaceAttached(ProtagonistGroup* self, CProtagonist* actor, GP(ProtagonistNode)* last,
    ProtagonistSubgroup* subgroup, ProtagonistQueue* avatars)
{
    ProtagonistNode* node = actor->groupNode;
    if (IsAvatar(actor)) {
        avatars->Add(node);
    } else {
        Place(node, subgroup, last);
        if (node->links.child) ProtagonistGroup__PlaceAttached(self, node->links.child, last, subgroup, avatars);
    }
    if (node->links.next) ProtagonistGroup__PlaceAttached(self, node->links.next, last, subgroup, avatars);
}

// Looks for something that is not an avatar in the tree of the avatar root, from actor on. If there is one, places it with
// everything between it and the root and returns 1.
extern "C" int ProtagonistGroup__PlaceAvatarBranch(ProtagonistGroup* self, CProtagonist* root, CProtagonist* actor,
    GP(ProtagonistNode)* last,
    ProtagonistSubgroup* subgroup, ProtagonistQueue* avatars)
{
    ProtagonistNode* node = actor->groupNode;
    if (!IsAvatar(actor)) {
        ProtagonistGroup__PlaceAncestors(self, root, node->links.parent, actor, last, subgroup, avatars);
        Place(node, subgroup, last);
        if (node->links.child) ProtagonistGroup__PlaceAttached(self, node->links.child, last, subgroup, avatars);
        return 1;
    }
    if (node->links.next) {
        if (ProtagonistGroup__PlaceAvatarBranch(self, root, node->links.next, last, subgroup, avatars)) return 1;
    }
    if (node->links.child) return ProtagonistGroup__PlaceAvatarBranch(self, root, node->links.child, last, subgroup, avatars);
    return 0;
}

// Places the actors from the root down to actor, avatars too, each with what is attached to it except the branch `from`,
// which the caller places.
extern "C" void ProtagonistGroup__PlaceAncestors(ProtagonistGroup* self, CProtagonist* root, CProtagonist* actor, CProtagonist* from,
    GP(ProtagonistNode)* last, ProtagonistSubgroup* subgroup, ProtagonistQueue* avatars)
{
    ProtagonistNode* node = actor->groupNode;
    if (actor != root) ProtagonistGroup__PlaceAncestors(self, root, node->links.parent, actor, last, subgroup, avatars);
    Place(node, subgroup, last);
    for (CProtagonist* child = node->links.child; child; child = node->links.next) {
        node = child->groupNode;
        if (child != from) {
            if (IsAvatar(child)) {
                avatars->Add(node);
            } else {
                Place(node, subgroup, last);
                if (node->links.child) ProtagonistGroup__PlaceAttached(self, node->links.child, last, subgroup, avatars);
            }
        }
    }
}

// Places an actor, its next siblings and all that is attached to them, avatars too.
extern "C" void ProtagonistGroup__PlaceAll(ProtagonistGroup* self, CProtagonist* actor, GP(ProtagonistNode)* last,
    ProtagonistSubgroup* subgroup)
{
    ProtagonistNode* node = actor->groupNode;
    Place(node, subgroup, last);
    if (node->links.next) ProtagonistGroup__PlaceAll(self, node->links.next, last, subgroup);
    if (node->links.child) ProtagonistGroup__PlaceAll(self, node->links.child, last, subgroup);
}

GP(SurfaceMap) gSurfaceMap = 0;

// Sets the surface type of the level geometry that has no other one, by name. An unknown name gives type 0.
extern "C" void SurfaceMap__SetDefaultSurfaceByName(SurfaceMap* self, const char* name)
{
    int type = CSurfaceTable__FindType(gSurfaces, name, -1);
    if (type < 0) type = 0;
    SurfaceMap__SetDefaultSurface(self, type);
}
