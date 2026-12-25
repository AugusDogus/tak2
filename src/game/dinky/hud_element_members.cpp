// Short members of the elements on the display of the Dinky games: the base class and the three timers.
#include "game/functions.h"
#include "game/dinky_hud.h"

#ifndef WHOLE_UNIT      // there they are the inline ones of game/menu.h and game/inline/dinky_elements.h
extern "C" {
void DinkyHudElement__dtor(DinkyHudElement* self, int flags)
{
    self->DinkyHudElement::~DinkyHudElement();
    if (flags & 1) operator delete(self);
}

void DinkyTimer__Start(DinkyTimer* self) { self->running = 1; }

void DinkyTimer__Stop(DinkyTimer* self) { self->running = 0; }

float DinkyCountDown__GetTime(DinkyCountDown* self) { return self->time; }

float DinkyTimeLimit__GetTime(DinkyTimeLimit* self) { return self->time; }

float DinkyTime__GetTime(DinkyTime* self) { return self->time; }
}
#endif
