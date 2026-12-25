#ifndef GAME_SNOWBOARD_H
#define GAME_SNOWBOARD_H
// What the files of the snowboard ride share: tricks and what the trick tracker reports, rails, animations and sounds. The classes
// AvatarBoardState and AvatarTrickTracker are in game/avatar_modes.h.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

// BoardTrick::kind
enum TrickKind {
    TRICK_GRAB = 0,                     // started by a sequence of buttons in the air, lasts as long as the held ones
    TRICK_ROLL = 1,                     // 1 to 3: turned by a stick axis, about the channel kind - 1
    TRICK_SPIN = 2,
    TRICK_FLIP = 3,
    TRICK_4 = 4,                        // starts like a grab
    TRICK_RAIL = 5                      // slide on a rail
};

// TrickKey::state. A key of a trick can match a button that is held or already released.
enum TrickKeyState {
    KEY_NONE = 0,                       // end of the list
    KEY_DOWN = 1,                       // in the history: held
    KEY_DOWN_OR_RELEASED = 2,
    KEY_HOLD = 3,                       // the trick ends when it is released
    KEY_RELEASED = 4
};
enum { NO_BUTTON = 20 };                // rows of AvatarInputMap::handlers are 0 to 18

struct TrickKey {
    S32 button;
    S32 state;
};

// BoardTrick::axis
enum TrickAxis {
    TRICK_STICK_X = 0,
    TRICK_STICK_Y = 1,
    TRICK_NO_AXIS = 3
};

// A trick, in the tables gNormalTricks and gTurboTricks.
struct BoardTrick {
    char name[20];
    S32 kind;                           // 0x14, TrickKind
    S32 axis;                           // 0x18, TrickAxis
    TrickKey keys[8];                   // 0x1C
    S32 startAnimation;                 // 0x5C
    S32 unk_60;                         // 0x60, -1 in all tricks, never read
    S32 endAnimation;                   // 0x64, -1 for none
    S32 points;                         // 0x68, per second
    F32 unk_6C;                         // 0x6C, set to 1, never read
    GP(BoardTrick) next;                // 0x70
};
SIZE_CHECK(BoardTrick, 0x74);

// A part of the time in the air, an element of AvatarTrickTracker::holds: the trick that was held and how far the rider turned.
struct TrickHold {
    GP(BoardTrick) trick;               // null: only turning
    F32 time;                           // seconds that the trick has lasted
    Vec3f from;                         // 0x08, degrees
    Vec3f to;                           // 0x14
    S32 feathers;                       // 0x20, AvatarTrickTracker::feathersCollected at the start
    GP(TrickHold) next;                 // 0x24
};
SIZE_CHECK(TrickHold, 0x28);

// What a step of the trick tracker reports to the ride.
struct TrickResult {
    U32 flags;
    S32 animation;                      // 0x04, to start, 0 for none
    S32 score;                          // 0x08, of the tricks that were landed
    F32 bounce;                         // 0x0C, of a crash: 0 upright, 4 upside down
    S32 feathers;                       // 0x10, extra feathers of the multiplier
};
SIZE_CHECK(TrickResult, 0x14);

// Rows of AvatarInputMap::handlers that only the snowboard uses, continuing AvatarInputId. Nothing on a GameCube controller sets
// input 10. The others count with and without L.
enum BoardInput {
    BOARD_INPUT_10 = 10,
    BOARD_INPUT_UP = 12,
    BOARD_INPUT_RIGHT = 13,
    BOARD_INPUT_DOWN = 14,
    BOARD_INPUT_LEFT = 15,
    BOARD_INPUT_Z = 16,
    BOARD_INPUT_L = 17,
    BOARD_INPUT_R = 18
};

// AvatarTrickTracker::state
enum RailState {
    RAIL_NONE = 0,
    RAIL_WANTED = 1,                    // the buttons are held, a rail is searched
    RAIL_RIDING = 2,
    RAIL_LEAVING = 3
};

// Script labels of the ride animations. The low byte is the kind, the high byte the variant.
enum BoardAnimationKind {
    BOARD_KIND_STAND = 1,
    BOARD_KIND_GLIDE = 2,
    BOARD_KIND_CROUCH = 3,
    BOARD_KIND_GRAB = 5,                // the tricks of gNormalTricks and gTurboTricks
    BOARD_KIND_CRASH = 6,
    BOARD_KIND_SLOPE = 7,
    BOARD_KIND_HOP = 8,
    BOARD_KIND_RAIL = 9
};
enum BoardAnimation {
    BOARD_ANIM_STAND = 0x101,
    BOARD_ANIM_GLIDE = 0x202,
    BOARD_ANIM_GLIDE_LEFT = 0x302,      // three stages, by how far the stick is pushed
    BOARD_ANIM_GLIDE_RIGHT = 0x402,
    BOARD_ANIM_GLIDE_LEFT_2 = 0x502,
    BOARD_ANIM_GLIDE_RIGHT_2 = 0x602,
    BOARD_ANIM_GLIDE_LEFT_3 = 0x702,
    BOARD_ANIM_GLIDE_RIGHT_3 = 0x802,
    BOARD_ANIM_CROUCH_LEFT = 0x903,
    BOARD_ANIM_CROUCH_RIGHT = 0xA03,
    BOARD_ANIM_CROUCH = 0xB03,
    BOARD_ANIM_JUMP = 0xC04,
    BOARD_ANIM_CRASH = 0x1006,
    BOARD_ANIM_SLOPE_DOWN = 0x1507,
    BOARD_ANIM_SLOPE_UP = 0x1607,
    BOARD_ANIM_HOP = 0x1A08,
    BOARD_ANIM_GRIND_FORWARD = 0x1B09,  // one of four, by the angle between the board and the rail
    BOARD_ANIM_GRIND_SIDE_1 = 0x1C09,
    BOARD_ANIM_GRIND_SIDE_2 = 0x1D09,
    BOARD_ANIM_GRIND_BACKWARD = 0x1E09,
    BOARD_ANIM_LEAVE_RAIL = 0x2009,
    BOARD_ANIM_WALL_SPLAT = 0x2500
};

// Tricks of the ride; both tables end with a null.
extern "C" {
extern GP(BoardTrick) gNormalTricks[];  // without turbo
extern GP(BoardTrick) gTurboTricks[];   // during a turbo

// Bits of TrickResult::flags. The first six turn the rider about an axis.
extern U32 kTrickRollLeft;
extern U32 kTrickSpinLeft;
extern U32 kTrickFlipLeft;
extern U32 kTrickRollRight;
extern U32 kTrickSpinRight;
extern U32 kTrickFlipRight;
extern U32 kTrickAnimation;
extern U32 kTrickCrash;
extern U32 kTrickHalfTurn;
extern U32 kTrickLanded;
}

// Indices of AvatarBoardState::sounds
enum BoardLoop {
    BOARD_LOOP_POWDER = 0,
    BOARD_LOOP_ROCK = 1,
    BOARD_LOOP_GLIDE = 2,
    BOARD_LOOP_3 = 3,                   // never started
    BOARD_LOOP_RAIL = 4,
    BOARD_LOOP_WIND = 5,
    BOARD_LOOP_WIND2 = 6,
    BOARD_LOOP_TURBO = 7
};

#endif
