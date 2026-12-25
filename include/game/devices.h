#ifndef GAME_DEVICES_H
#define GAME_DEVICES_H
// All things that an avatar uses or that act on it. The order of the classes is the original one: it decides the order of the vtables of the unit game.
#include "game/array.h"
#include "game/avatar_modes.h"
#include "game/chain.h"
#include "game/collision.h"
#include "game/events.h"
#include "game/floating_body.h"
#include "game/model.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/sound.h"
#include "game/vehicle.h"
#include "game/weapons.h"

// In this order
#include "game/trigger_box.h"
#include "game/vol_trigger.h"
#include "game/plant.h"
#include "game/exploder.h"
#include "game/device.h"
#include "game/enemy_class.h"
#include "game/napalm.h"
#include "game/zipline.h"
#include "game/trampoline.h"
#include "game/teeter.h"
#include "game/power_cannon.h"
#include "game/catapult.h"
#include "game/suspension_bridge.h"
#include "game/bee_swarm.h"
#include "game/river_things.h"
#include "game/nutcracker.h"
#include "game/rope.h"

#define kNoSetting 3.39e38f         // what Attr__ReadFloat returns for a missing value

// Event to the avatars: the rider gets out, and the thing it rides goes back to its start.
enum { EVENT_DISMOUNT = 0x02C };

#endif
