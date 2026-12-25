// Script natives that send events and listen for them, and the frame time.
#define OWNS_8000FE0C
#include "game/functions.h"
#include "game/engine.h"
#include "game/events.h"
#include "game/script.h"
#include "game/simple.h"
#include "game/world.h"

extern "C" {
int GetTopType(ts_Actor* ts, int thread) asm("ScriptTopType");
void SendEventToAll(CEventDispatcher* events, int id, int data, CActor* sender) asm("CEventDispatcher__SendToAll");
}

// Pops the data of an event: a number, a string (owned: to be freed after the event), or nothing.
// A macro, since an inline function keeps the address of owned in a register.
#define POP_EVENT_DATA(ts, thread, data, owned)         \
    switch (GetTopType(ts, thread)) {                   \
    case TS_INT:                                        \
    case TS_FLOAT:                                      \
        data = ts_PopInt(ts, thread);                   \
        break;                                          \
    case TS_STRING:                                     \
    case TS_TEMP_STRING:                                \
    case TS_HEAP_STRING:                                \
        data = (int)ts_PopString(ts, thread, &owned);   \
        break;                                          \
    }

extern "C" {
// Sends the event on top of the stack from the actor of the script. The event decides which arguments follow.
// Without a receiver it goes to the groups in its high half.
void TriggerEvent(ts_Actor* ts, int thread) {
    int event = ts_PopInt(ts, thread);
    void* data = 0;
    CActor* receiver = 0;
    float number;
    int value;
    switch (event) {
    // No arguments, like every event that is not listed.
    case 0x1002C: case 0x10056: case 0x10077: case 0x100B7: case 0x100FD: case 0x10102: case 0x10146: case 0x10147:
    case 0x1015A: case 0x20033: case 0x2003B: case 0x20043: case 0x20044: case 0x2009F: case 0x200A0: case 0x2012C:
    case 0x8009C: case 0x800E5: case 0x800F6: case 0x8010D: case 0x80113: case 0x80114: case 0x80117: case 0x8011F:
    case 0x80120: case 0x8014B: case 0x8015D: case 0xA0070:
    // The original lists more of them. How many is known from its compares, these ids are guesses.
    case 0x10020: case 0x10023: case 0x10081: case 0x10090: case 0x100AD: case 0x1012A: case 0x1012B: case 0x10150:
    case 0x10159: case 0x1015C: case 0x1015E: case 0x20086: case 0x80080: case 0x8009B: case 0x800A4: case 0x800A6:
    case 0x800EB: case 0x800EC: case 0x800F8: case 0x80135: case 0x80155: case 0x80157: case 0x90068:
        if (data) {}        // keeps the case apart from the default
        break;
    // A float and the receiver.
    case 0x2000B: case 0x200AE: case 0x200AF: case 0x200C4: case 0x300D9:
        number = ts_PopFloat(ts, thread);
        data = &number;
        receiver = ts_PopActor(ts, thread, 0);
        break;
    // The receiver.
    case 0xA00E6:
        receiver = ts_PopActor(ts, thread, 1);
        break;
    // The receiver and an int.
    case 0x100AB: case EVENT_TO_ACTORS | EVENT_NEW_STATE: case 0x20031: case 0x20032: case 0x200D8: case 0x200EA:
        receiver = ts_PopActor(ts, thread, 0);
        value = ts_PopInt(ts, thread);
        data = &value;
        break;
    // An int.
    case EVENT_TO_AVATARS | EVENT_SET_START: case 0x2004E: case 0x20051: case 0x8002F: case 0x8003C: case 0x80063:
    case 0x80064: case 0x80125:
        value = ts_PopInt(ts, thread);
        data = &value;
        break;
    // To the actor of the script itself.
    case 0x20059:
        receiver = ts->actorInfo.actor;
        break;
    // A float and the receiver.
    case 0x2006A: case 0x2006B:
        number = ts_PopFloat(ts, thread);
        data = &number;
        receiver = ts_PopActor(ts, thread, 0);
        break;
    // A pointer.
    case 0x2006D: case 0x2007A: case 0x8010E: case 0x8011E:
        data = (void*)ts_PopInt(ts, thread);
        break;
    // The receiver.
    case 0x100A7: case 0x100A8: case 0x100A9: case 0x100AA: case 0x100D5: case 0x100DA:
    case 0x20007: case 0x20008: case 0x20009: case EVENT_TO_ACTORS | EVENT_GO: case EVENT_TO_ACTORS | EVENT_STOP:
    case 0x2000E: case 0x20025: case EVENT_TO_ACTORS | EVENT_AVATAR_RELEASED: case 0x2002E: case 0x2003F: case 0x20040:
    case 0x20041: case 0x20045: case 0x20046: case 0x2004B: case 0x2004C: case 0x2004D: case 0x20067: case 0x2006E:
    case 0x2006F: case 0x20083: case 0x200B0: case 0x200B1: case 0x200C5: case 0x200E7: case 0x200ED: case 0x200FA:
    case 0x2011D: case 0x20121: case 0x20122: case 0x20156: case 0x300C0: case 0x300C1: case 0x300C2: case 0x300CF:
        receiver = ts_PopActor(ts, thread, 0);
        break;
    // A pointer and the receiver.
    case 0x30074: case 0x3008D:
        data = (void*)ts_PopInt(ts, thread);
        receiver = ts_PopActor(ts, thread, 0);
        break;
    }
    CEventDispatcher__SendTo(&gEvents, event, (int)data, ts->actorInfo.actor, receiver);
}

// Sends an event with any data to the groups in its high half.
void TriggerEventData(ts_Actor* ts, int thread) {
    int event = ts_PopInt(ts, thread);
    int data = 0;
    int owned = 0;
    POP_EVENT_DATA(ts, thread, data, owned)
    if (gWorld->logEvents) {
        DebugPrintf("%s (%08x) sends event %08x (%d) to everybody", ts->actorInfo.name, ts, event, event & 0xFFFF);
        DebugPrintf(", pData = %08x (unknown type)", data);
    }
    CEventDispatcher__Send((char*)&gEvents, event, data, ts->actorInfo.actor, 0);
    if (owned && data) delete[] (char*)data;
}

// Sends an event with any data to one actor, the last argument.
void TriggerEventDataToActor(ts_Actor* ts, int thread) {
    int event = ts_PopInt(ts, thread);
    int data = 0;
    int owned = 0;
    POP_EVENT_DATA(ts, thread, data, owned)
    CActor* receiver = ts_PopActor(ts, thread, 0);
    if (gWorld->logEvents) {
        ts_Actor* to = receiver->ts;
        DebugPrintf("%s (%08x) sends event %08x (%d) to actor %s (%08x)", ts->actorInfo.name, ts, event, event & 0xFFFF,
                    to->actorInfo.name, to);
        DebugPrintf(", pData = %08x (unknown type)", data);
    }
    CEventDispatcher__SendTo(&gEvents, event, data, ts->actorInfo.actor, receiver);
    if (owned && data) delete[] (char*)data;
}

// Sends an event with any data to every handler, registered or not.
void TriggerEventToAll(ts_Actor* ts, int thread) {
    int event = ts_PopInt(ts, thread);
    int data = 0;
    int owned = 0;
    POP_EVENT_DATA(ts, thread, data, owned)
    SendEventToAll(&gEvents, event, data, ts->actorInfo.actor);
    if (owned && data) delete[] (char*)data;
}

// Makes the actor of the script receive the events to actors. The argument is the entry point of its AI script for them.
void ListenForEvents(ts_Actor* ts, int thread) {
    int label = ts_PopInt(ts, thread);
    CSimple* self = (CSimple*)ts->actorInfo.actor;
    EventHandler* handler = self;
    CEventDispatcher__Register((char*)&gEvents, (char*)handler, EVENT_TO_ACTORS);
    self->eventLabel = label;
}

void GetFrameSec(ts_Actor* ts, int thread) { ts_PushFloat(ts, thread, gTime.dt); }
}
