#ifndef GAME_INLINE_GAME_H
#define GAME_INLINE_GAME_H
// What the nine units with the scripts of the game and the avatar begin with. The compiler puts the strings of inline functions
// into .rodata even when nothing calls them, so the order of these headers is the order of the strings in the game.
#include "game/inline/variables.h"
#include "game/inline/sound_driver.h"
#include "game/inline/new.h"
#include "game/inline/frame.h"
#include "game/inline/menu.h"
#include "game/inline/terrain.h"
#include "game/inline/coll_part.h"
#include "game/inline/surf_surf.h"
#include "game/signal.h"
#include "game/inline/query.h"
#include "game/inline/camera.h"
#include "game/inline/ava_surf.h"
#include "game/inline/avatar.h"
#include "game/inline/functor.h"
#include "game/inline/water.h"

#endif
