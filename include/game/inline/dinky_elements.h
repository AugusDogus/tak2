#ifndef GAME_INLINE_DINKY_ELEMENTS_H
#define GAME_INLINE_DINKY_ELEMENTS_H
// Inline members of the timers on the display of the Dinky games.
#include "game/menu.h"

inline float DinkyCountDown::GetTime() { return time; }
inline float DinkyTimeLimit::GetTime() { return time; }
inline float DinkyTime::GetTime() { return time; }

#endif
