// ProtagonistSubgroup, the actors that can reach each other in a frame: its constructor and destructor.
#define OWNS_8023E73C
#include "game/functions.h"
#include "game/offset.h"
#include "game/rigid_body.h"

extern "C" char lbl_80381208[];         // vtable of ProtagonistSubgroup

// The constructor.
extern "C" ProtagonistSubgroup* ProtagonistSubgroup__Construct(ProtagonistSubgroup* self, ActorListOwner* owner)
{
    ActorList__ctor(self, (int)owner);
    OFF(void*, self, 0x08) = lbl_80381208;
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
        owner->ActorListOwner_v01(node);
        int unused = 0;
        if (actor->deleteWhenUnlisted) unused = actor->listNodes == 0;
        if (unused && actor) delete actor;
    }
}
