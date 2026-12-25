// ProtagonistSubgroup, the actors that can reach each other in a frame: its constructor and destructor.
#include "game/functions.h"
#include "game/rigid_body.h"

ProtagonistSubgroup::ProtagonistSubgroup(ActorListOwner* owner) : ActorList(owner)
{
    next = 0;
    prev = 0;
}

// Frees the nodes, and each actor that was only kept until it left its last list.
ProtagonistSubgroup::~ProtagonistSubgroup()
{
    while (head) {
        ActorListNode* node = head;
        CActor* actor = node->actor;
        owner->FreeNode(node);
        int unlisted = 0;
        if (actor->deleteWhenUnlisted) unlisted = actor->listNodes == 0;
        if (unlisted && actor) delete actor;
    }
}
