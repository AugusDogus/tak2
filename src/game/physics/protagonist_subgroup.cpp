// ProtagonistSubgroup, the actors that can reach each other in a frame: its constructor and destructor.
#include "game/functions.h"
#include "game/offset.h"
#include "game/rigid_body.h"

extern "C" char ProtagonistSubgroup__vtable[];         // vtable of ProtagonistSubgroup

// The constructor.
extern "C" ProtagonistSubgroup* ProtagonistSubgroup__Construct(ProtagonistSubgroup* self, ActorListOwner* owner)
{
    ActorList__ctor(self, (int)owner);
    OFF(char*, self, 0x08) = ProtagonistSubgroup__vtable;
    self->next = 0;
    self->prev = 0;
    return self;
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
