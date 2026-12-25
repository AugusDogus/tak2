#ifndef GAME_EVENTS_H
#define GAME_EVENTS_H
// Class ids of collision objects and actors, event ids, and the event dispatcher.
#include "port/types.h"
#include "math/vec.h"
#include "game/check.h"

class CActor;
class CEventDispatcher;
class CPickup;
class CSimple;
struct Model;
class Weapon;

// Class id with the mask that selects its subclasses (descriptive name). The first word of every actor and collision
// object is its class id. The globals are declared as arrays: scalar declarations give other code.
struct TypeId {
    U32 value;
    U32 mask;
    U32 childMask;        // bits that number the direct subclasses
    S32 childShift;       // 0x0C

    // Bits needed for the numbers 0 to last.
    static U32 BitsFor(int last)
    {
        U32 bits = 0;
        for (int n = last; n > 0; n >>= 1) bits++;
        return bits;
    }
    static U32 LowMask(U32 bits)
    {
        U32 mask = 0;
        for (U32 i = 0; i < bits; i++) mask = (mask << 1) | 1;
        return mask;
    }

    // The ids are bit fields from the top down: a class hands out the bits below its own to its subclasses 1 to last.
    TypeId() {}
    explicit TypeId(int last)
    {
        U32 bits = BitsFor(last);
        childShift = 32 - bits;
        value = 0;
        mask = 0;
        childMask = LowMask(bits) << childShift;
    }
    TypeId(const TypeId& parent, int number, int last = 0)
    {
        U32 bits = BitsFor(last);
        value = parent.value | (number << parent.childShift);
        mask = parent.mask | parent.childMask;
        childShift = parent.childShift - bits;
        childMask = LowMask(bits) << childShift;
    }

    // Copies member by member; the assignment that the compiler makes copies a block.
    TypeId& operator=(const TypeId& o) {
        value = o.value;
        mask = o.mask;
        childMask = o.childMask;
        childShift = o.childShift;
        return *this;
    }
    const TypeId& Ref() const { return *this; }
    bool Is(U32 type) const { return (type & mask) == value; }
};
SIZE_CHECK(TypeId, 0x10);

static inline bool IsType(const void* object, const TypeId* id) { return (*(const U32*)object & id->mask) == id->value; }

extern "C" {
extern TypeId kClass_Root[];
extern TypeId kClass_Static[];
extern TypeId kClass_Actor[];
extern TypeId kClass_QueryLine[];
extern TypeId kClass_QueryXZ[];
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
    EVENT_WEAPON_HIT = 0x00F,            // a CSimple tells its script about a hit; data: WeaponHitEvent
    EVENT_SETTINGS_CHANGED = 0x010,      // a tuning value of the avatar was set in the console
    EVENT_NEW_STATE = 0x011,
    EVENT_AVATAR_MOUNTED = 0x012,        // an avatar got onto a mount or into a vehicle
    EVENT_BLAST = 0x015,                 // data: BlastEvent
    EVENT_VOLUME_ENTERED = 0x01E,        // an avatar entered a CVolTrigger (data for the level script: its id), or an actor a CTriggerBox
    EVENT_VOLUME_LEFT = 0x01F,
    EVENT_FALL_DEATH = 0x021,            // data: F32 delay before removal, or null
    EVENT_ACTOR_REMOVED = 0x023,         // the sender goes away: forget pointers to it
    EVENT_AVATAR_RELEASED = 0x026,       // end of a grab
    EVENT_TOUCHED = 0x027,               // a CSimple tells its script about a contact with the sender; data: TouchEvent
    EVENT_DISMOUNT = 0x02C,              // to a rider: gets out; the power cannon and the throne also go back to their start
    EVENT_HIT_LANDED = 0x037,            // to the one whose attack hit the sender
    EVENT_AVATAR_RESPAWN = 0x039,        // an avatar starts again; data: S32 player number
    EVENT_BROKEN = 0x05C,                // a breakable object came apart
    EVENT_TOUCHED_BY = 0x061,            // the sender touched the receiver; data: TouchEvent
    EVENT_SET_START = 0x065,             // data: address of a pointer to the instance to start from
    EVENT_AVATAR_TRIGGER_CHECKPOINT = 0x066,
    EVENT_ACTIVATE = 0x071,
    EVENT_DEACTIVATE = 0x072,
    EVENT_PICKUP_TOUCHED = 0x074,        // data: PickupTouch
    EVENT_SPAWN_GREMLIN = 0x086,
    EVENT_GAIN_HEALTH = 0x08A,
    EVENT_CUTSCENE_BEGIN = 0x094,        // to an actor that a cutscene takes over
    EVENT_CUTSCENE_RELEASED = 0x095,     // to an actor that a cutscene gives back
    EVENT_AVATAR_DIED = 0x096,
    EVENT_CUTSCENE_STARTED = 0x0A4,      // data: name of the cutscene
    EVENT_AREA_ATTACK = 0x0C6,           // data: AreaAttackEvent
    EVENT_FIND_TARGET = 0x0DC,           // data: FindTargetEvent
    EVENT_CHECK_TRIGGER = 0x0E0,         // to a CTriggerBox: the sender may be inside now
    EVENT_LEAVE_TRIGGER = 0x0E1,         // to a CTriggerBox: the sender is not inside any more
    EVENT_EXPLODE = 0x10C,
    EVENT_CREDITS = 0x10F,
    EVENT_AVATAR_SHUT_OFF = 0x11B,
    EVENT_CHECK_TARGET = 0x134,          // data: S32 answer that the receiver may clear
    EVENT_TEETER_TILTED = 0x138,         // the board is more than 10 degrees nearer to level than at the start
    EVENT_TRAMPOLINE_SPEED = 0x13A,      // data: S32 vertical speed
    EVENT_EAGLE_ATTACK = 0x13D,          // the sender is the spirit eagle, the receiver its prey
    EVENT_FIND_PREY = 0x13E,             // of the spirit eagle, data: TargetSearch (missile.h)
    EVENT_HINT_SHOWN = 0x13F,            // data: S32 hint number
    EVENT_LEVEL_GO = 0x149,              // "levelgo" and "levelstop" of a cutscene
    EVENT_LEVEL_STOP = 0x14A,
    EVENT_REFRESH_UNLOCKABLES = 0x150
};

// Data of EVENT_FIND_NEAREST_AVATAR.
struct FindNearestEvent {
    Vec3f pos;
    F32 distanceSq;       // 0x0C, of found; the first avatar answers at any distance, the others only if they are closer
    GP(CActor) found;     // 0x10
};

// Data of EVENT_BLAST.
struct BlastEvent {
    S32 kind;
    S32 weapon;           // 0x04, WeaponId; PickupKind if a pickup went off; -1 for none
    Vec3f pos;            // 0x08
    F32 innerRadius;      // 0x14
    F32 radius;           // 0x18
    F32 power;            // 0x1C
    S32 knockUp;          // 0x20, zero: avatars are not thrown upwards
    BlastEvent() { kind = 0; weapon = -1; }
};
OFFSET_CHECK(BlastEvent, radius, 0x18);

// Data of EVENT_WEAPON_HIT.
struct WeaponHitEvent {
    GP(Weapon) weapon;
    GP(S32) result;       // 0x04, answer to the weapon
    GP(CSimple) actor;    // 0x08, the one that was hit
    GP(Vec3f) point;      // 0x0C
    GP(Vec3f) vel;        // 0x10, of the missile or of the actor that was hit
    GP(Model) model;      // 0x14, of the actor
    GP(Vec3f) normal;     // 0x18
};
SIZE_CHECK(WeaponHitEvent, 0x1C);

// Data of EVENT_TOUCHED and EVENT_TOUCHED_BY.
struct TouchEvent {
    GP(Vec3f) pos;
    GP(Vec3f) normal;     // 0x04
    S32 surface;          // 0x08
};
SIZE_CHECK(TouchEvent, 0xC);

// Data of EVENT_PICKUP_TOUCHED, which a pickup sends to the actor that touched it.
struct PickupTouch {
    GP(CPickup) pickup;
    Vec3f pos;            // 0x04
    Vec3f up;             // 0x10
    S32 taken;            // 0x1C, answer of the receiver
};
SIZE_CHECK(PickupTouch, 0x20);

// Data of EVENT_AREA_ATTACK and EVENT_FIND_TARGET: a cone at pos. FindTargetEvent__TestActor tests an actor against it.
struct FindTargetEvent {
    Vec3f pos;
    F32 unk_C;            // argument of AttackEnemyRadius, never read
    F32 range;            // 0x10
    F32 arc;              // 0x14, opening angle in degrees; negative: the cone points backwards
    F32 heading;          // 0x18, radians
    S32 kind;             // 0x1C
    GP(CActor) found;     // 0x20
    F32 bestAngle;        // 0x24, degrees between the heading and found
    F32 maxPitch;         // 0x28, degrees up or down, 0 for any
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

    CEventDispatcher();           // 0x801CA4CC
    ~CEventDispatcher();          // 0x801CA4E4
};
SIZE_CHECK(CEventDispatcher, 0xA4);
OFFSET_CHECK(CEventDispatcher, single, 0x20);

// Event names known to the scripts (name from the recovered functions).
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

    EventNameRegistry();  // 0x8028BF40
};
SIZE_CHECK(EventNameRegistry, 0x18);

// Name of an event for the level data.
struct EventNameEntry {
    GP(const char) name;
    S32 id;
};

extern "C" EventNameEntry gDefaultEventNames[];     // the first names of the registry, ends with a null name

extern "C" {
extern CEventDispatcher gEvents;
extern EventNameRegistry gEventNames;
}

#endif
