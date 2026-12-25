#ifndef GAME_EVENTS_H
#define GAME_EVENTS_H
// Class ids of collision objects and actors, event ids, and the event dispatcher.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

class CActor;
class CEventDispatcher;

// Class id with the mask that selects its subclasses (descriptive name). The first word of every actor and collision
// object is its class id. The globals are declared as arrays: scalar declarations give other code.
struct TypeId {
    U32 value;
    U32 mask;
    U32 childMask;        // bits that number the direct subclasses
    S32 childShift;       // 0x0C

    bool Is(U32 type) const { return (type & mask) == value; }
};
SIZE_CHECK(TypeId, 0x10);

static inline bool IsType(const void* object, const TypeId* id) { return (*(const U32*)object & id->mask) == id->value; }

extern "C" {
extern TypeId kClass_Root[];
extern TypeId kClass_40000000[];
extern TypeId kClass_Actor[];
extern TypeId kClass_64000000[];
extern TypeId kClass_68000000[];
extern TypeId kClass_Protagonist[];
extern TypeId kClass_Simple[];
extern TypeId kClass_Floater[];
extern TypeId kClass_Mover[];
extern TypeId kClass_Avatar[];
extern TypeId kClass_Catapult[];
extern TypeId kClass_Missile[];
extern TypeId kClass_Fighter[];
extern TypeId kClass_Pickup[];
extern TypeId kClass_Enemy[];
}

// Groups of receivers, in the high half of an event id. An id without a group is only good for a direct send.
enum EventGroup {
    EVENT_TO_AVATARS = 0x10000,
    EVENT_TO_ACTORS = 0x20000,
    EVENT_TO_GAME = 0x40000,
    EVENT_TO_LEVEL = 0x80000    // the level script
};

// Event numbers, the low half of an event id. SpawnGremlin, Go, Stop, NewState, Activate and Deactivate are registered
// by name in the game, EVENT_AVATAR_TRIGGER_CHECKPOINT is printed by it; the other names are descriptive. Numbers in the
// range up to 0x15F that are not listed are used without a known meaning.
enum EventId {
    EVENT_FIND_NEAREST_AVATAR = 0x000,   // data: FindNearestEvent
    EVENT_GO = 0x00C,
    EVENT_STOP = 0x00D,
    EVENT_NEW_STATE = 0x011,
    EVENT_AVATAR_MOUNTED = 0x012,        // an avatar got onto a mount or into a vehicle
    EVENT_BLAST = 0x015,                 // data: BlastEvent
    EVENT_FALL_DEATH = 0x021,            // data: F32 delay before removal, or null
    EVENT_ACTOR_REMOVED = 0x023,         // the sender goes away: forget pointers to it
    EVENT_AVATAR_RELEASED = 0x026,       // end of a grab
    EVENT_BROKEN = 0x05C,                // a breakable object came apart
    EVENT_SET_START = 0x065,             // data: address of a pointer to the instance to start from
    EVENT_AVATAR_TRIGGER_CHECKPOINT = 0x066,
    EVENT_ACTIVATE = 0x071,
    EVENT_DEACTIVATE = 0x072,
    EVENT_SPAWN_GREMLIN = 0x086,
    EVENT_GAIN_HEALTH = 0x08A,
    EVENT_AVATAR_DIED = 0x096,
    EVENT_AREA_ATTACK = 0x0C6,           // data: AreaAttackEvent
    EVENT_FIND_TARGET = 0x0DC,           // data: FindTargetEvent
    EVENT_AVATAR_SHUT_OFF = 0x11B,
    EVENT_CHECK_TARGET = 0x134,          // data: S32 answer that the receiver may clear
    EVENT_HINT_SHOWN = 0x13F,            // data: S32 hint number
    EVENT_REFRESH_UNLOCKABLES = 0x150
};

// Data of EVENT_FIND_NEAREST_AVATAR.
struct FindNearestEvent {
    Vec3f pos;
    F32 range;            // 0x0C, squared distance: only avatars closer than this answer
    GP(CActor) found;     // 0x10
};

// Data of EVENT_BLAST.
struct BlastEvent {
    S32 kind;
    S32 owner;            // 0x04, -1 for none
    Vec3f pos;            // 0x08
    F32 innerRadius;      // 0x14
    F32 radius;           // 0x18
    F32 power;            // 0x1C
    S32 knockUp;          // 0x20, zero: avatars are not thrown upwards
    BlastEvent() { kind = 0; owner = -1; }
};
OFFSET_CHECK(BlastEvent, radius, 0x18);

// Data of EVENT_AREA_ATTACK and EVENT_FIND_TARGET.
struct FindTargetEvent {
    Vec3f pos;
    F32 unk_C;
    F32 range;            // 0x10
    F32 unk_14;
    F32 unk_18;
    S32 kind;             // 0x1C
    GP(CActor) found;     // 0x20
    F32 unk_24;
    F32 unk_28;
};
typedef FindTargetEvent AreaAttackEvent;
SIZE_CHECK(FindTargetEvent, 0x2C);

// Receiver of events, a base of actors, managers and tuning tables (descriptive name). The constructor adds the object
// to the list of all handlers, CEventDispatcher__Register makes it receive event groups.
class EventHandler {
public:
    GP(EventHandler) prev;        // registered receivers
    GP(EventHandler) next;        // 0x04
    GP(EventHandler) nextAll;     // 0x08, every handler, newest first through prevAll
    GP(EventHandler) prevAll;     // 0x0C
    GP(CEventDispatcher) dispatcher; // 0x10, null when not registered
    U32 groups;                   // 0x14
    // vtable pointer at 0x18

    EventHandler();                                                   // 0x801CA3F4
    virtual ~EventHandler();                                          // slot 0, 0x801CA458
    // The sender is the ts_Actor for the find and area attack events that scripts send.
    virtual void HandleEvent(int id, void* data, CActor* sender) = 0; // slot 1
};
SIZE_CHECK(EventHandler, 0x1C);

// Sends events to the registered handlers.
class CEventDispatcher {
public:
    GP(EventHandler) first;       // registered receivers
    GP(EventHandler) lastAll;     // 0x04, every handler
    U32 allowedGroups;            // 0x08
    U32 lowestGroup;              // 0x0C, bit of the lowest group with a receiver
    S32 lowestBit;                // 0x10, its number
    S32 highestBit;               // 0x14
    U32 usedGroups;               // 0x18
    U32 singleGroups;             // 0x1C, groups with exactly one receiver, found in single
    GP(EventHandler) single[32];  // 0x20
    GFN(EventHandler*, resolve, (CActor*)); // 0xA0, receiver of an actor that is not a CSimple
};
SIZE_CHECK(CEventDispatcher, 0xA4);
OFFSET_CHECK(CEventDispatcher, single, 0x20);

// Event names known to the scripts (name from the matched registry functions).
struct EventName {
    GP(EventName) next;
    S32 id;
    char name[1];         // 0x08, as long as needed
};
struct EventNameRegistry {
    GP(EventName) first;
    S32 firstId;          // 0x04
    S32 lastId;           // 0x08
    S32 emptyNameId;      // 0x0C, result for an empty name
    S32 nextId;           // 0x10
    S32 initialised;      // 0x14
};
SIZE_CHECK(EventNameRegistry, 0x18);

extern "C" {
extern CEventDispatcher gEvents;
extern EventNameRegistry lbl_803D5328;
}

#endif
