#include "port/types.h"
struct FloatRide;
typedef void (FloatRide::*Method)();
extern "C" {
extern char lbl_8036B060[];               // vtable of the component
extern char lbl_8036D610[];               // vtable of the event handler base
extern char lbl_8036B128[], lbl_8036B108[];   // vtables of the two event handler kinds
}
// event handler base
struct Event {
    S32 on;
    GP(char) vt;
    Event() { vt = lbl_8036D610; on = 0; }
};
// sets the vtable of the derived class before its members are constructed
struct EventKind : Event { EventKind(char* v) { vt = v; } };
struct Param { S32 a, b; char pad[0x3c]; Param() { b = 0; } };
// event handlers bound to a method of the component
struct EventA : EventKind {
    GP(FloatRide) self;
    Method method;
    Param param;
    EventA() : EventKind(lbl_8036B128) { self = 0; method = 0; }
};
struct EventB : EventKind {
    GP(FloatRide) self;
    Method method;
    EventB() : EventKind(lbl_8036B108) { self = 0; method = 0; }
};
struct Base { char pad[0x12c]; Base(char*, int) asm("fn_800DA920"); };
struct State { char pad[0x1a8]; State(char*, FloatRide*) asm("fn_801691C0"); };
struct FloatRide {
    GP(char) owner;
    GP(char) vt;
    Base base;
    State state;
    EventA onA;
    EventB onB;
    S32 pad348;
    S32 tuning;
    char pad350[0x554 - 0x350];
    S32 active;
    FloatRide(char* o) : owner(o), vt(lbl_8036B060), base(o, 0), state(o, this), tuning(0), active(1) {}
};
inline void* operator new(unsigned, void* p) { return p; }
// constructor of the float-ride component (owner)
extern "C" FloatRide* fn_80165AF4(void* p, char* owner)
{
    return new (p) FloatRide(owner);
}
