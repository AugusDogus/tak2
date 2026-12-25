// The actors of a level: the table of actor types, the factory, and the environment, which loads the level file (.env).
#include "game/functions.h"
#include "game/actor_types.h"
#include "game/array.h"
#include "game/devices.h"
#include "game/files.h"
#include "game/floater.h"
#include "game/pickups.h"
#include "game/river_things.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/variables.h"
#include "game/world.h"

// Every type name that a level file can have.
static const ActorTypeInfo gActorTypes[] = {
    { "ignore", ACTOR_NONE, ACTOR_CLASS_NONE, 0, 0 },
    { "none", ACTOR_NONE, ACTOR_CLASS_NONE, 0, 0 },
    { "simple", ACTOR_SIMPLE, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "floater", ACTOR_FLOATER, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "mover", ACTOR_MOVER, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "fighter", ACTOR_FIGHTER, ACTOR_CLASS_FIGHTER, 0, 0x10000000 },
    { "pickup", ACTOR_PICKUP, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "exploder", ACTOR_EXPLODER, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "plant", ACTOR_PLANT, ACTOR_CLASS_PLANT, 0, 0x01000000 },
    { "rope", ACTOR_ROPE, ACTOR_CLASS_ROPE, 0x10c0, 0x01000000 },
    { "SuspensionBridge", ACTOR_SUSPENSION_BRIDGE, ACTOR_CLASS_SUSPENSION_BRIDGE, 0xc0, 0x10000000 },
    { "teeter", ACTOR_TEETER, ACTOR_CLASS_TEETER, 0, 0x10000000 },
    { "trampoline", ACTOR_TRAMPOLINE, ACTOR_CLASS_TRAMPOLINE, 0, 0x01000000 },
    { "voltrigger", ACTOR_VOLTRIGGER, ACTOR_CLASS_VOL_TRIGGER, 0, 0x10400000 },
    { "zipline", ACTOR_ZIPLINE, ACTOR_CLASS_ZIPLINE, 0xc0, 0x04000000 },
    { "device", ACTOR_DEVICE, ACTOR_CLASS_DEVICE, 0, 0x05000000 },
    { "sunspritegenerator", ACTOR_SUNSPRITEGENERATOR, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "magicSphereGenerator", ACTOR_MAGIC_SPHERE_GENERATOR, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "HeadShrinkerGenerator", ACTOR_HEAD_SHRINKER_GENERATOR, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "playerBlocker", ACTOR_PLAYER_BLOCKER, ACTOR_CLASS_SIMPLE, 0x1000, 0x04000000 },
    { "bear", ACTOR_BEAR, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "beaver", ACTOR_BEAVER, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "beaverclone", ACTOR_BEAVERCLONE, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "beehive", ACTOR_BEEHIVE, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "bees", ACTOR_BEES, ACTOR_CLASS_BEE_SWARM, 0x40, 0x10000000 },
    { "blacksheep", ACTOR_BLACKSHEEP, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "boar", ACTOR_BOAR, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "chicken", ACTOR_CHICKEN, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "deadtree", ACTOR_DEADTREE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "flea", ACTOR_FLEA, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "frog", ACTOR_FROG, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "gator", ACTOR_GATOR, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "deathgator", ACTOR_DEATHGATOR, ACTOR_CLASS_FLOATER, 0x40, 0x10000000 },
    { "generic door", ACTOR_GENERIC_DOOR, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "mummy", ACTOR_MUMMY, ACTOR_CLASS_MOVER, 0xc0, 0x10000000 },
    { "needlz", ACTOR_NEEDLZ, ACTOR_CLASS_FIGHTER, 0xc0, 0x10000000 },
    { "phoenix", ACTOR_PHOENIX, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "pinz", ACTOR_PINZ, ACTOR_CLASS_FIGHTER, 0xc0, 0x10000000 },
    { "rhino", ACTOR_RHINO, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "sheep", ACTOR_SHEEP, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "skunk", ACTOR_SKUNK, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "squirrel", ACTOR_SQUIRREL, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "tikimengrunt", ACTOR_TIKIMENGRUNT, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "tikimenshaman", ACTOR_TIKIMENSHAMAN, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "tikimenwarrior", ACTOR_TIKIMENWARRIOR, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmarestalker", ACTOR_NIGHTMARESTALKER, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmareangler", ACTOR_NIGHTMAREANGLER, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmareimp", ACTOR_NIGHTMAREIMP, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmarepuffer", ACTOR_NIGHTMAREPUFFER, ACTOR_CLASS_ENEMY, 0x40, 0x10000800 },
    { "nightmarespawner", ACTOR_NIGHTMARESPAWNER, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmareoctopus", ACTOR_NIGHTMAREOCTOPUS, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmarespider", ACTOR_NIGHTMARESPIDER, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "nightmarespiderang", ACTOR_NIGHTMARESPIDERANG, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "happy", ACTOR_HAPPY, ACTOR_CLASS_ENEMY, 0x40, 0x10000000 },
    { "plantmini", ACTOR_PLANTMINI, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "pitmonster", ACTOR_PITMONSTER, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "pitbase", ACTOR_PITBASE, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "trap", ACTOR_TRAP, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "GolumGruntKayak", ACTOR_GOLUM_GRUNT_KAYAK, ACTOR_CLASS_RIVER_RUN_WOODY, 0x40, 0x10000000 },
    { "SrLac", ACTOR_SR_LAC, ACTOR_CLASS_FLOATER, 0x40, 0x10000000 },
    { "SrLacDriver", ACTOR_SR_LAC_DRIVER, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "guardian", ACTOR_GUARDIAN, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "Tenticle", ACTOR_TENTICLE, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "TenticleCannon", ACTOR_TENTICLE_CANNON, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "HappySpawner", ACTOR_HAPPY_SPAWNER, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "Target Dummy", ACTOR_TARGET_DUMMY, ACTOR_CLASS_EXPLODER, 0x40, 0x01000000 },
    { "Target Dummy Spawner", ACTOR_TARGET_DUMMY_SPAWNER, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "Blobbie", ACTOR_BLOBBIE, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "Blobbie Spawner", ACTOR_BLOBBIE_SPAWNER, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "SpiritEagle", ACTOR_SPIRIT_EAGLE, ACTOR_CLASS_FLOATER, 0x40, 0 },
    { "ALCMY_A_purple_grub", ACTOR_ALCMY_A_PURPLE_GRUB, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_purple_fly", ACTOR_ALCMY_A_PURPLE_FLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_purple_dragonfly", ACTOR_ALCMY_A_PURPLE_DRAGONFLY, ACTOR_CLASS_FLOATER, 0xc0, 0x14000010 },
    { "ALCMY_A_blue_beetle", ACTOR_ALCMY_A_BLUE_BEETLE, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_blue_butterfly", ACTOR_ALCMY_A_BLUE_BUTTERFLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_green_fly", ACTOR_ALCMY_A_GREEN_FLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_yellow_dragonfly", ACTOR_ALCMY_A_YELLOW_DRAGONFLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_red_butterfly", ACTOR_ALCMY_A_RED_BUTTERFLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_dream_slug", ACTOR_ALCMY_A_DREAM_SLUG, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_dream_slugbig", ACTOR_ALCMY_A_DREAM_SLUGBIG, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "ALCMY_A_dream_fly", ACTOR_ALCMY_A_DREAM_FLY, ACTOR_CLASS_PICKUP, 0xc0, 0x14000010 },
    { "Alchemy_Teeter", ACTOR_ALCHEMY_TEETER, ACTOR_CLASS_TEETER, 0, 0x10000000 },
    { "Alchemy_Mushroom", ACTOR_ALCHEMY_MUSHROOM, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "Alchemy_Bug_Nest", ACTOR_ALCHEMY_BUG_NEST, ACTOR_CLASS_EXPLODER, 0x40, 0x01000000 },
    { "Alchemy_Dream_Spawner", ACTOR_ALCHEMY_DREAM_SPAWNER, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "feather", ACTOR_FEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "purplefeather", ACTOR_PURPLEFEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "bluefeather", ACTOR_BLUEFEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "yellowfeather", ACTOR_YELLOWFEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "spawnfeather", ACTOR_SPAWNFEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "tiki", ACTOR_TIKI, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "JujuPowerup", ACTOR_JUJU_POWERUP, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "RattlePowerup", ACTOR_RATTLE_POWERUP, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "sunsprite", ACTOR_SUNSPRITE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "magicSphere", ACTOR_MAGIC_SPHERE, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "ALCMY_Animal", ACTOR_ALCMY_ANIMAL, ACTOR_CLASS_PICKUP, 0, 0x14000012 },
    { "ALCMY_Mineral", ACTOR_ALCMY_MINERAL, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_Purple", ACTOR_ALCMY_MINERAL_PURPLE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_Blue", ACTOR_ALCMY_MINERAL_BLUE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_Green", ACTOR_ALCMY_MINERAL_GREEN, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_Yellow", ACTOR_ALCMY_MINERAL_YELLOW, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_Red", ACTOR_ALCMY_MINERAL_RED, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Vegetable", ACTOR_ALCMY_VEGETABLE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Scroll", ACTOR_ALCMY_SCROLL, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "DreamMana", ACTOR_DREAM_MANA, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "bolahead", ACTOR_BOLAHEAD, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "headshrinker", ACTOR_HEADSHRINKER, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "riftPiece", ACTOR_RIFT_PIECE, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "dinkygood", ACTOR_DINKYGOOD, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "dinkybad", ACTOR_DINKYBAD, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "ManaMania", ACTOR_MANA_MANIA, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "Dragonfly", ACTOR_DRAGONFLY, ACTOR_CLASS_PICKUP, 0, 0x04000010 },
    { "MovingDreamMana", ACTOR_MOVING_DREAM_MANA, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "MiniDreamMana", ACTOR_MINI_DREAM_MANA, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "MiniSpawnFeather", ACTOR_MINI_SPAWN_FEATHER, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_DR_Purple", ACTOR_ALCMY_MINERAL_DR_PURPLE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_DR_Blue", ACTOR_ALCMY_MINERAL_DR_BLUE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_DR_Green", ACTOR_ALCMY_MINERAL_DR_GREEN, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_DR_Yellow", ACTOR_ALCMY_MINERAL_DR_YELLOW, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_Mineral_DR_Red", ACTOR_ALCMY_MINERAL_DR_RED, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_blue_berry", ACTOR_ALCMY_V_BLUE_BERRY, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_blue_pinecone", ACTOR_ALCMY_V_BLUE_PINECONE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_green_pear", ACTOR_ALCMY_V_GREEN_PEAR, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_green_pinecone", ACTOR_ALCMY_V_GREEN_PINECONE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_Purple_Berry", ACTOR_ALCMY_V_PURPLE_BERRY, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_purple_pinecone", ACTOR_ALCMY_V_PURPLE_PINECONE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_red_melon", ACTOR_ALCMY_V_RED_MELON, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_red_pinecone", ACTOR_ALCMY_V_RED_PINECONE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_yellow_pinecone", ACTOR_ALCMY_V_YELLOW_PINECONE, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "ALCMY_V_yellow_squash", ACTOR_ALCMY_V_YELLOW_SQUASH, ACTOR_CLASS_PICKUP, 0, 0x04000012 },
    { "beaver check point", ACTOR_BEAVER_CHECK_POINT, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "check point volume", ACTOR_CHECK_POINT_VOLUME, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "check point destination", ACTOR_CHECK_POINT_DESTINATION, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "check point trigger to dest", ACTOR_CHECK_POINT_TRIGGER_TO_DEST, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "trigger volume", ACTOR_TRIGGER_VOLUME, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "fall to death", ACTOR_FALL_TO_DEATH, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "end of level", ACTOR_END_OF_LEVEL, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "approach boss fight", ACTOR_APPROACH_BOSS_FIGHT, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "level switch", ACTOR_LEVEL_SWITCH, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "particle trigger", ACTOR_PARTICLE_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "pressure plate", ACTOR_PRESSURE_PLATE, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "sound trigger", ACTOR_SOUND_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "spawn point", ACTOR_SPAWN_POINT, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "trigger plate", ACTOR_TRIGGER_PLATE, ACTOR_CLASS_TRIGGER_BOX, 0, 0x01000000 },
    { "tripwire", ACTOR_TRIPWIRE, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "warp fx trigger", ACTOR_WARP_FX_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "water path", ACTOR_WATER_PATH, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "sequence start", ACTOR_SEQUENCE_START, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "sequence check point", ACTOR_SEQUENCE_CHECK_POINT, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "raceTrigger", ACTOR_RACE_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "spawnKillTrigger", ACTOR_SPAWN_KILL_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "TimedHintTrigger", ACTOR_TIMED_HINT_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "ShamanLevelUpTrigger", ACTOR_SHAMAN_LEVEL_UP_TRIGGER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "Trigger Exploder", ACTOR_TRIGGER_EXPLODER, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "enter trigger volume", ACTOR_ENTER_TRIGGER_VOLUME, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "enter trigger volume-off", ACTOR_ENTER_TRIGGER_VOLUME_OFF, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "floater change params", ACTOR_FLOATER_CHANGE_PARAMS, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "stop left right", ACTOR_STOP_LEFT_RIGHT, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "riftKillSetHorizTrg", ACTOR_RIFT_KILL_SET_HORIZ_TRG, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "HoleInRR3", ACTOR_HOLE_IN_RR3, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "floatingplatform", ACTOR_FLOATINGPLATFORM, ACTOR_CLASS_MOVER, 0, 0x01000000 },
    { "shrine", ACTOR_SHRINE, ACTOR_CLASS_DEVICE, 0, 0x05000000 },
    { "warp_shrine", ACTOR_WARP_SHRINE, ACTOR_CLASS_DEVICE, 0, 0x05000000 },
    { "health_shrine", ACTOR_HEALTH_SHRINE, ACTOR_CLASS_DEVICE, 0, 0x05000000 },
    { "animal_totem", ACTOR_ANIMAL_TOTEM, ACTOR_CLASS_DEVICE, 0, 0 },
    { "alchemy_shrine", ACTOR_ALCHEMY_SHRINE, ACTOR_CLASS_DEVICE, 0, 0 },
    { "choose_animal", ACTOR_CHOOSE_ANIMAL, ACTOR_CLASS_DEVICE, 0, 0 },
    { "telescope", ACTOR_TELESCOPE, ACTOR_CLASS_DEVICE, 0, 0 },
    { "particlejuju", ACTOR_PARTICLEJUJU, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "partjr", ACTOR_PARTJR, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "rift kill floater", ACTOR_RIFT_KILL_FLOATER, ACTOR_CLASS_MOVER, 0, 0x12000000 },
    { "rift kill floater delay", ACTOR_RIFT_KILL_FLOATER_DELAY, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "rift kill floater sleep die", ACTOR_RIFT_KILL_FLOATER_SLEEP_DIE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "stick camera", ACTOR_STICK_CAMERA, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "stick camera params", ACTOR_STICK_CAMERA_PARAMS, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "front camera", ACTOR_FRONT_CAMERA, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "front camera params", ACTOR_FRONT_CAMERA_PARAMS, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "path camera", ACTOR_PATH_CAMERA, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "riser platform", ACTOR_RISER_PLATFORM, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "position reset", ACTOR_POSITION_RESET, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "spawn dropper", ACTOR_SPAWN_DROPPER, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "spawn generator", ACTOR_SPAWN_GENERATOR, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "spawn generator exp", ACTOR_SPAWN_GENERATOR_EXP, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "nightmare object", ACTOR_NIGHTMARE_OBJECT, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "stink", ACTOR_STINK, ACTOR_CLASS_FLOATER, 0x40, 0x10000000 },
    { "stinkweed", ACTOR_STINKWEED, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "acornpile", ACTOR_ACORNPILE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "pathplatform", ACTOR_PATHPLATFORM, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "floatandfade", ACTOR_FLOATANDFADE, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "notchedtree", ACTOR_NOTCHEDTREE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "loggenerator", ACTOR_LOGGENERATOR, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "Dart Shooter", ACTOR_DART_SHOOTER, ACTOR_CLASS_FIGHTER, 0, 0x10000000 },
    { "Rotating Dart Shooter", ACTOR_ROTATING_DART_SHOOTER, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "Tippy Disc", ACTOR_TIPPY_DISC, ACTOR_CLASS_TIPPY_DISC, 0, 0x10000000 },
    { "Rotating Block", ACTOR_ROTATING_BLOCK, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "Wall Block", ACTOR_WALL_BLOCK, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "Twist Bridge", ACTOR_TWIST_BRIDGE, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "patrolnodebear", ACTOR_PATROLNODEBEAR, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "patrolnodebeaver", ACTOR_PATROLNODEBEAVER, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "vineattach", ACTOR_VINEATTACH, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "RiftGenerator", ACTOR_RIFT_GENERATOR, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "sliding block", ACTOR_SLIDING_BLOCK, ACTOR_CLASS_FLOATER, 0, 0x01000000 },
    { "floating block", ACTOR_FLOATING_BLOCK, ACTOR_CLASS_TRIGGER_BOX, 0, 0x01000000 },
    { "reciprocating block", ACTOR_RECIPROCATING_BLOCK, ACTOR_CLASS_FLOATER, 0x10, 0x01000000 },
    { "Pushable Block", ACTOR_PUSHABLE_BLOCK, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "cage", ACTOR_CAGE, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "cagelarge", ACTOR_CAGELARGE, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "cagesmall", ACTOR_CAGESMALL, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "woodydoor", ACTOR_WOODYDOOR, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "finish line", ACTOR_FINISH_LINE, ACTOR_CLASS_TRIGGER_BOX, 0, 0x01000000 },
    { "woodybridge", ACTOR_WOODYBRIDGE, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "explodingrockslide", ACTOR_EXPLODINGROCKSLIDE, ACTOR_CLASS_SIMPLE, 0x40, 0x10000000 },
    { "Swinging Block", ACTOR_SWINGING_BLOCK, ACTOR_CLASS_FLOATER, 0x40, 0x10000000 },
    { "Falling Floor", ACTOR_FALLING_FLOOR, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "River Floater", ACTOR_RIVER_FLOATER, ACTOR_CLASS_RIVER_FLOATER, 0x40, 0x10000000 },
    { "Falling Block", ACTOR_FALLING_BLOCK, ACTOR_CLASS_MOVER, 0, 0x01000000 },
    { "explodingbarrel", ACTOR_EXPLODINGBARREL, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "explodingdummy", ACTOR_EXPLODINGDUMMY, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "shaketree", ACTOR_SHAKETREE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "sheep motor", ACTOR_SHEEP_MOTOR, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "sheep motor belt", ACTOR_SHEEP_MOTOR_BELT, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "sheep motor trg", ACTOR_SHEEP_MOTOR_TRG, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "sheepster wheel", ACTOR_SHEEPSTER_WHEEL, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "Vent", ACTOR_VENT, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "DreamSwirl", ACTOR_DREAM_SWIRL, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "DreamSwirlToo", ACTOR_DREAM_SWIRL_TOO, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "DreamBlob", ACTOR_DREAM_BLOB, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "CurlyPlatform", ACTOR_CURLY_PLATFORM, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "GrdBrkBlock", ACTOR_GRD_BRK_BLOCK, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "BellyJuju", ACTOR_BELLY_JUJU, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "pathedblock", ACTOR_PATHEDBLOCK, ACTOR_CLASS_MOVER, 0, 0x01000000 },
    { "bearbalance", ACTOR_BEARBALANCE, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "drmtwrexploder", ACTOR_DRMTWREXPLODER, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "fusebox", ACTOR_FUSEBOX, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "circuitgunk", ACTOR_CIRCUITGUNK, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "circuitfusegunk", ACTOR_CIRCUITFUSEGUNK, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "circuitcharge", ACTOR_CIRCUITCHARGE, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "hide show instance", ACTOR_HIDE_SHOW_INSTANCE, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "shock segment", ACTOR_SHOCK_SEGMENT, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "orbit floater", ACTOR_ORBIT_FLOATER, ACTOR_CLASS_FLOATER, 0, 0x01000000 },
    { "powerswitch", ACTOR_POWERSWITCH, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "powerbridge", ACTOR_POWERBRIDGE, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "powercannon", ACTOR_POWERCANNON, ACTOR_CLASS_POWER_CANNON, 0x40, 0x10000000 },
    { "nutcracker", ACTOR_NUTCRACKER, ACTOR_CLASS_NUTCRACKER, 0, 0x10000000 },
    { "powerball", ACTOR_POWERBALL, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "powertower", ACTOR_POWERTOWER, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "planetariumpump", ACTOR_PLANETARIUMPUMP, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "TriggeredFader", ACTOR_TRIGGERED_FADER, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "tlalocguardian", ACTOR_TLALOCGUARDIAN, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "tlaloc", ACTOR_TLALOC, ACTOR_CLASS_FIGHTER, 0x40, 0x10000000 },
    { "tlalocsheep", ACTOR_TLALOCSHEEP, ACTOR_CLASS_MOVER, 0x40, 0x10000000 },
    { "TlalocShield", ACTOR_TLALOC_SHIELD, ACTOR_CLASS_FLOATER, 0x40, 0x10000000 },
    { "DeathWatcher", ACTOR_DEATH_WATCHER, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "platformFloater", ACTOR_PLATFORM_FLOATER, ACTOR_CLASS_FLOATER, 0, 0x10000000 },
    { "TimerTrigger", ACTOR_TIMER_TRIGGER, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "RiftTeleporter", ACTOR_RIFT_TELEPORTER, ACTOR_CLASS_TRIGGER_BOX, 0, 0x10000000 },
    { "RiftPortal", ACTOR_RIFT_PORTAL, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "RiftPortalSpawner", ACTOR_RIFT_PORTAL_SPAWNER, ACTOR_CLASS_SIMPLE, 0, 0x10000000 },
    { "gyroscope", ACTOR_GYROSCOPE, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "MirrorImage", ACTOR_MIRROR_IMAGE, ACTOR_CLASS_SIMPLE, 0, 0 },
    { "pandnRift", ACTOR_PANDN_RIFT, ACTOR_CLASS_FIGHTER, 0, 0x10000000 },
    { "hangingbridge", ACTOR_HANGINGBRIDGE, ACTOR_CLASS_MOVER, 0, 0x10000000 },
    { "boomdustpile", ACTOR_BOOMDUSTPILE, ACTOR_CLASS_EXPLODER, 0, 0x01000000 },
    { "finalBossPillar", ACTOR_FINAL_BOSS_PILLAR, ACTOR_CLASS_SIMPLE, 0, 0x1 },
    { "finalBossPillarExplodeSmall", ACTOR_FINAL_BOSS_PILLAR_EXPLODE_SMALL, ACTOR_CLASS_EXPLODER, 0, 0x10000000 },
    { "finalBossPillarExplodeMed", ACTOR_FINAL_BOSS_PILLAR_EXPLODE_MED, ACTOR_CLASS_EXPLODER, 0, 0x10000000 },
    { "finalBossPillarExplodeBig", ACTOR_FINAL_BOSS_PILLAR_EXPLODE_BIG, ACTOR_CLASS_EXPLODER, 0, 0x10000000 },
    { "grapnel pole", ACTOR_GRAPNEL_POLE, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
    { "Splash", ACTOR_SPLASH, ACTOR_CLASS_SIMPLE, 0, 0x01000000 },
};
enum { kNumActorTypeNames = sizeof(gActorTypes) / sizeof(gActorTypes[0]) };

extern "C" {
// Without the varargs flag of memcpy in game/array.h.
void* CopyBytes(void* to, const void* from, unsigned size) asm("memcpy");


// Row of the type table, 0 for an unknown name. The first call sorts the table by name.
const ActorTypeInfo* FindActorTypeInfo(const char* name)
{
    static GP(const ActorTypeInfo) sorted[kNumActorTypeNames];      // the rows by name
    static S32 numSorted = 0;
    static S32 firstStep = 0;                                       // of the binary search
    if (!numSorted) {
        numSorted = kNumActorTypeNames;
        firstStep = 1;
        do firstStep = firstStep + firstStep;
        while (firstStep - 1 < numSorted);
        firstStep = firstStep / 2 - 1;
        for (int i = 0; i < numSorted; i++) {
            int at = 0;
            while (at < i && strcasecmp(gActorTypes[i].name, sorted[at]->name) > 0) at++;
            for (int k = i - 1; k >= at; k--) sorted[k + 1] = sorted[k];
            sorted[at] = &gActorTypes[i];
        }
    }
    int pos = firstStep;
    int step = pos + 1;
    while (step) {
        step /= 2;
        if (pos < numSorted) {
            int order = strcasecmp(name, sorted[pos]->name);
            if (order == 0) return sorted[pos];
            if (!(order < 0)) {
                pos += step;
                continue;
            }
        }
        pos -= step;
    }
    return 0;
}

// ActorType, -1 for an unknown name.
int ActorTypeIdFromName(const char* name)
{
    const ActorTypeInfo* info = FindActorTypeInfo(name);
    if (info) return info->type;
    return -1;
}

// First name of the type, 0 for an unknown one.
const char* ActorTypeNameFromId(int type)
{
    const ActorTypeInfo* info = gActorTypes;
    for (int i = 0; i < kNumActorTypeNames; i++, info++)
        if (info->type == type) return info->name;
    return 0;
}

// Layers that an actor of this type is in (CStageEntity::category).
Flags ActorTypeCategoryFromName(const char* name)
{
    const ActorTypeInfo* info = FindActorTypeInfo(name);
    if (info) return Flags(info->category);
    return kLayerNone;
}

// Creates an actor by the name of its type. 0 for an unknown name and for the types without a class.
CSimple* CreateActorByTypeName(const char* name)
{
    static char label[16];      // "ENV:" and the type of the actor that was created last
    const ActorTypeInfo* info = FindActorTypeInfo(name);
    if (!info) {
        CmdCon__PrintNotify(gConsole, "!!!!! InitializeEnvironment: Unknown entity type: \"%s\" <<<<<<<<<<<<<<<<<<<<<<<<<\n", name);
        return 0;
    }
    strcpy(label, "ENV:");
    CSimple* actor = 0;
    strncat(label, name, sizeof(label) - 1 - strlen(label));
    switch (info->actorClass) {
    case ACTOR_CLASS_SIMPLE: actor = new CSimple; break;
    case ACTOR_CLASS_FLOATER: actor = new CFloater; break;
    case ACTOR_CLASS_MOVER: actor = new CMover; break;
    case ACTOR_CLASS_TEETER: actor = new CTeeter; break;
    case ACTOR_CLASS_TRAMPOLINE: actor = new CTrampoline; break;
    case ACTOR_CLASS_PICKUP: actor = new CPickup; break;
    case ACTOR_CLASS_ROPE: actor = new CRope; break;
    case ACTOR_CLASS_PLANT: actor = new CPlant; break;
    case ACTOR_CLASS_FIGHTER: actor = new CFighter; break;
    case ACTOR_CLASS_DEVICE: actor = new CDevice; break;
    case ACTOR_CLASS_TRIGGER_BOX: actor = new CTriggerBox; break;
    case ACTOR_CLASS_EXPLODER: actor = new CExploder; break;
    case ACTOR_CLASS_VOL_TRIGGER: actor = new CVolTrigger; break;
    case ACTOR_CLASS_ZIPLINE: actor = new CZipline; break;
    case ACTOR_CLASS_SUSPENSION_BRIDGE: actor = new CSuspensionBridge; break;
    case ACTOR_CLASS_ENEMY: actor = new CEnemy; break;
    case ACTOR_CLASS_BEE_SWARM: actor = new CBeeSwarm; break;
    case ACTOR_CLASS_TIPPY_DISC: actor = new CTippyDisc; break;
    case ACTOR_CLASS_RIVER_RUN_WOODY: actor = new CRiverRunWoody; break;
    case ACTOR_CLASS_RIVER_FLOATER: actor = new CRiverFloater; break;
    case ACTOR_CLASS_POWER_CANNON: actor = new CPowerCannon; break;
    case ACTOR_CLASS_NUTCRACKER: actor = new CNutcracker; break;
    case ACTOR_CLASS_NONE: break;
    default: break;
    }
    if (actor) {
        CSimple__SetName(actor, name);
        actor->actorType = info->type;
        Flags layers(info->layers);
        actor->collisionLayers = layers.Only(kLayer1FBFFFFF.Plus(kLayer00400000));
        CSimple__UpdateCollisionMask(actor);
    }
    return actor;
}
}

Environment::Environment() { actors = 0; }

Environment::~Environment() { delete actors; }

extern "C" {
static inline int IsNull(void* p) { return p == 0; }

// Creates all actors of a level and takes them through the passes. Those that the current phase of the game does not have
// are removed at the end. Returns 0 if there is no level file.
int Environment__Load(Environment* self, char* level)
{
    CSimple* actor;
    int i;
    self->actors = new Array<EnvironmentActor>(128);
    if (!PropertyStream__Open(&gAttrReader, level)) return 0;
    self->loaded = gAttrReader.IsOpen();
    int phase = CPersistentData__GetInt(&gGame->persistentData, "phase");

    gAttrReader.passDone = 0;
    char* name = PropertyStream__ReadFirstEnvName(&gAttrReader);
    if (name) {
        do {
            LoadIdleCallback();
            if (!Environment__LoadObject(name, 0, 0)) {
                EnvironmentActor entry;
                entry.settings[0] = name;
                actor = CreateActorByTypeName(name);
                if (actor) {
                    PropertyStream__SetHasAttributes(&gAttrReader, actor);
                    int created = actor->Setup();
                    actor->category |= ActorTypeCategoryFromName(name);
                    if (created) {
                        entry.actor = actor;
                        entry.settingsSize[0] = gAttrReader.cursor - entry.settings[0];
                        self->actors->Add(entry);
                    } else {
                        delete actor;
                    }
                }
            }
            name = PropertyStream__ReadEnvName(&gAttrReader);
        } while (!IsNull(name));
    }
    gAttrReader.passDone = 1;
    PropertyStream__OnActorsCreated(&gAttrReader);
    for (i = 0; i < self->actors->Count(); i++) Environment__SetActorType(self, self->actors->At(i).actor);

    gAttrReader.passDone = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[1] = gAttrReader.Cursor();
        CSimple__LoadAIScript(actor, 0);
        if (actor->ts->threads[TS_THREAD_AI]) {
            actor->ts->threads[TS_THREAD_AI]->flags |= TS_STARTED;
            CSimple__ReadAIParameters(actor);
            actor->ts->threads[TS_THREAD_AI]->flags &= ~TS_STARTED;
        }
        self->actors->At(i).settingsSize[1] = gAttrReader.Cursor() - self->actors->At(i).settings[1];
    }

    gAttrReader.passDone = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[2] = gAttrReader.Cursor();
        if (actor->ts->threads[TS_THREAD_AI]) CSimple__RunAIScript(actor);
        self->actors->At(i).settingsSize[2] = gAttrReader.Cursor() - self->actors->At(i).settings[2];
    }

    gAttrReader.passDone = 0;
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        self->actors->At(i).settings[3] = gAttrReader.Cursor();
        actor->PostSetup();
        self->actors->At(i).settingsSize[3] = gAttrReader.Cursor() - self->actors->At(i).settings[3];
    }
    gAttrReader.passDone = 1;
    PropertyStream__Close(&gAttrReader, level);

    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        if (!actor->phaseEnabled[phase]) {
            delete actor;
            self->actors->RemoveAt(i);
            i--;
        }
    }
    // An alligator that leaps out of the water needs the splashes.
    for (i = 0; i < self->actors->Count(); i++) {
        LoadIdleCallback();
        actor = self->actors->At(i).actor;
        if (actor->actorType == ACTOR_GATOR && ts_GetVarInt(actor->ts, TS_THREAD_AI, "bLeaper") == 1) {
            SplashSpawner__LoadModels(gWorld->splashes, CGameMgr__FindLevel(gGame, level), 1);
            break;
        }
    }
    return 1;
}

// Sets the type of an actor from its name. Chickens are pushed in another way than the rest.
void Environment__SetActorType(Environment*, CSimple* actor)
{
    int type = ActorTypeIdFromName(actor->name);
    actor->actorType = type;
    if (type == ACTOR_CHICKEN) actor->pushHint = kHintImpotent;
}

// Index of an actor, -1 if it is not from the level file.
int Environment__FindActor(Environment* self, CSimple* actor)
{
    for (int i = 0; i < self->actors->Count(); i++)
        if (actor == self->actors->Get(i).actor) return i;
    return -1;
}

// Bytes that Environment__CopySettings copies.
int Environment__GetSettingsSize(Environment* self, int index)
{
    if (index == -1 || !self->loaded) return 0;
    EnvironmentActor& entry = self->actors->At(index);
    int size = 0;
    for (int i = 0; i < EnvironmentActor::kNumPasses; i++) size += entry.settingsSize[i];
    return size;
}

// Copies the settings of an actor in the order of the passes, for the save game. Environment__CreateActorFromSettings creates the actor from them.
int Environment__CopySettings(Environment* self, int index, char* out)
{
    if (index == -1 || !self->loaded) return 0;
    EnvironmentActor& entry = self->actors->At(index);
    int size = 0;
    for (int i = 0; i < EnvironmentActor::kNumPasses; i++) {
        if (entry.settingsSize[i]) {
            CopyBytes(out, entry.settings[i], entry.settingsSize[i]);
            out += entry.settingsSize[i];
        }
        size += entry.settingsSize[i];
    }
    return size;
}

// Creates one actor from settings that Environment__CopySettings copied.
CSimple* Environment__CreateActorFromSettings(Environment* self, char* settings, int)
{
    PropertyStream__SetData(&gAttrReader, settings);
    char* name = Attr__ReadString(&gAttrReader, 0, 0);
    CSimple* actor = CreateActorByTypeName(name);
    if (!actor) return 0;
    actor->hasAttributes = 1;
    if (!actor->Setup()) {
        delete actor;
        PropertyStream__SetData(&gAttrReader, 0);
        return 0;
    }
    Flags category = ActorTypeCategoryFromName(name);
    actor->category |= category;
    Environment__SetActorType(self, actor);
    CSimple__LoadAIScript(actor, 0);
    ts_Thread* thread = actor->ts->threads[TS_THREAD_AI];
    if (thread) {
        thread->flags |= TS_STARTED;
        CSimple__ReadAIParameters(actor);
        actor->ts->threads[TS_THREAD_AI]->flags &= ~TS_STARTED;
        if (actor->ts->threads[TS_THREAD_AI]) CSimple__RunAIScript(actor);
    }
    actor->PostSetup();
    PropertyStream__SetData(&gAttrReader, 0);
    return actor;
}

// Forgets the actors, which belong to the actor manager.
void Environment__ClearEntityList(Environment* self)
{
    if (self->actors) {
        delete self->actors;
        self->actors = 0;
    }
}

// Called in every frame.
void Environment__Update(Environment*) {}
}
