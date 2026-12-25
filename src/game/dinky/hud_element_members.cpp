// Short members of the elements on the display of the Dinky games: the base class and the three timers.
#define OWNS_80182D00
#include "game/functions.h"
#include "game/menu.h"

DinkyHudElement::~DinkyHudElement() {}

// DinkyTimer::Start.
extern "C" void DinkyTimer__Start(DinkyTimer* self) { self->running = 1; }

void DinkyTimer::Stop() { running = 0; }

float DinkyCountDown::GetTime() { return time; }

float DinkyTimeLimit::GetTime() { return time; }

float DinkyTime::GetTime() { return time; }
