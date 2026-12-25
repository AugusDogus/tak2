#ifndef GAME_ACTOR_LIST_H
#define GAME_ACTOR_LIST_H
// The lists that hold and update the actors.
#include "port/types.h"
#include "game/check.h"

class ActorList;
class CActor;

// Membership of an actor in a list.
struct ActorListNode {
    GP(CActor) actor;
    GP(ActorListNode) prevOfActor;  // 0x04
    GP(ActorListNode) nextOfActor;  // 0x08
    GP(ActorList) list;             // 0x0C
    GP(ActorListNode) prev;         // 0x10
    GP(ActorListNode) next;         // 0x14
    // vtable pointer at 0x18

    ActorListNode(CActor* actor, ActorList* list);                          // 0x8023E4B0
    virtual ~ActorListNode();
};
SIZE_CHECK(ActorListNode, 0x1C);
OFFSET_CHECK(ActorListNode, next, 0x14);

// Hands out the nodes of its lists.
class ActorListOwner {
public:
    // vtable pointer at 0x00
    virtual ActorListNode* CreateNode(CActor* actor, ActorList* list) = 0; // slot 0, creates a node
    virtual void FreeNode(ActorListNode* node) = 0;               // slot 1, frees a node
};
SIZE_CHECK(ActorListOwner, 0x4);

// List of actors (the methods are descriptive).
class ActorList {
public:
    GP(ActorListNode) head;
    GP(ActorListOwner) owner;       // 0x04
    // vtable pointer at 0x08

    ActorList(ActorListOwner* owner);                                       // 0x8023DE0C
    virtual ~ActorList();                                                   // slot 0, 0x8023DE2C
    virtual void BeginFrame();                                           // slot 1, 0x8023E1D0: PreUpdate
    virtual void Advance();                                           // slot 2, 0x8023E234: Step in small steps
    virtual void EndFrame();                                           // slot 3, 0x8023E2E8: PostUpdate
    virtual void UpdateModels();                                           // slot 4, 0x8023E34C: UpdateModel

    // Next node, the first one after 0.
    ActorListNode* Next(ActorListNode* node)
    {
        if (node) return node->next;
        return head;
    }
};
SIZE_CHECK(ActorList, 0xC);

#endif
