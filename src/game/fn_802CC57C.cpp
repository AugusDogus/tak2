// Source adapted from dbzsagas-decomp (CC0)
#include "port/types.h"
extern "C" {
struct EzNode { GP(EzNode) parent; char pad[4]; GP(EzNode) next; GP(EzNode) prev; GP(char) vt; };
}
extern "C" void EzNode__InsertAfter(EzNode* self, EzNode* other)
{
    if (other == 0) return;
    if (other == self) return;
    PORT_FNAT(void, (void*), other->vt, 0x44)((char*)other + PORT_F(S16, other->vt, 0x40));
    other->parent = self->parent;
    other->next = self->next;
    other->prev = self;
    if (self->next != 0)
        self->next->prev = other;
    self->next = other;
}
