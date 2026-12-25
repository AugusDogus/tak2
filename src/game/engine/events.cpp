// Event handlers and the dispatcher that sends them events, singly or by groups.
#include "game/functions.h"
#include "game/events.h"
#include "game/simple.h"

// Class of a part that the object below owns (descriptive name). Its destructor is in engine_globals.cpp.
class UnusedOwnedObject {
public:
    char unk_00[0x24];
    // vtable pointer at 0x24

    virtual ~UnusedOwnedObject();
};

// Object with a buffer and a part; nothing in the game refers to it or to its vtable (descriptive name).
struct BufferOwner {
    GP(void) buffer;
    GP(UnusedOwnedObject) part;     // 0x04
    GP(const char) vtable;          // 0x08
};

extern "C" {
extern const char BufferOwner__vtable[];           // vtable of BufferOwner

// Destructor of BufferOwner.
void BufferOwner__dtor(BufferOwner* self, int flags) {
    UnusedOwnedObject* part = self->part;
    self->vtable = BufferOwner__vtable;
    if (part) delete part;
    if (self->buffer) MemFree(self->buffer);
    if (flags & 1) delete self;
}
}

EventHandler::EventHandler() {
    prev = 0;
    next = 0;
    dispatcher = 0;
    groups = 0;
    nextAll = 0;
    prevAll = 0;
    CEventDispatcher__LinkHandler(&gEvents, this);
}

EventHandler::~EventHandler() {
    if (dispatcher) {
        CEventDispatcher__Unregister(dispatcher, this);
        dispatcher = 0;
    }
    CEventDispatcher__UnlinkHandler(&gEvents, this);
}

extern "C" {
// Constructor of the dispatcher; CEventDispatcher__Init sets the rest.
CEventDispatcher* CEventDispatcher__Construct(CEventDispatcher* self) {
    self->first = 0;
    self->allowedGroups = 0;
    self->lastAll = 0;
    return self;
}

// Destructor of the dispatcher.
void CEventDispatcher__Destroy(CEventDispatcher* self, int flags) {
    if (flags & 1) delete self;
}

void CEventDispatcher__Init(CEventDispatcher* self, U32 allowedGroups, EventHandler* (*resolve)(CActor*)) {
    self->first = 0;
    self->usedGroups = 0;
    self->singleGroups = 0;
    self->allowedGroups = allowedGroups;
    self->lowestGroup = 0;
    self->lowestBit = 32;
    self->highestBit = -1;
    self->resolve = resolve;
}

// Makes a handler receive the events of the given groups. Does nothing if it is registered already.
void CEventDispatcher__Register(CEventDispatcher* self, EventHandler* handler, U32 groups) {
    if (handler->dispatcher) return;
    U32 allowed = groups & self->allowedGroups;
    handler->dispatcher = self;
    handler->groups = allowed;
    EventHandler* first = self->first;
    if (first == 0) {
        handler->next = 0;
        handler->prev = 0;
    } else {
        handler->prev = 0;
        handler->next = first;
        first->prev = handler;
    }
    U32 singleGroups = self->singleGroups & ~allowed;
    self->first = handler;
    U32 usedGroups = self->usedGroups;
    U32 newGroups = usedGroups ^ (usedGroups | allowed);
    self->singleGroups = singleGroups;
    if (newGroups != 0) {
        U32 group = 1;
        for (int i = 0; i < 32; i++, group <<= 1) {
            if (newGroups & group) {
                self->singleGroups |= group;
                self->single[i] = handler;
                if (i < self->lowestBit) {
                    self->lowestGroup = group;
                    self->lowestBit = i;
                }
                if (i > self->highestBit) self->highestBit = i;
            }
        }
    }
    self->usedGroups |= allowed;
}

// Takes a handler out of its groups. The groups stay marked as used.
void CEventDispatcher__Unregister(CEventDispatcher* self, EventHandler* handler) {
    if (handler == self->first) self->first = handler->next;
    if (handler->prev) handler->prev->next = handler->next;
    if (handler->next) handler->next->prev = handler->prev;
    if (handler->groups & self->singleGroups) self->singleGroups &= ~handler->groups;
    handler->prev = 0;
    handler->next = 0;
    handler->dispatcher = 0;
    handler->groups = 0;
}

// Adds a handler to the list of all handlers.
void CEventDispatcher__LinkHandler(CEventDispatcher* self, EventHandler* handler) {
    handler->nextAll = 0;
    handler->prevAll = self->lastAll;
    if (self->lastAll) self->lastAll->nextAll = handler;
    self->lastAll = handler;
}

void CEventDispatcher__UnlinkHandler(CEventDispatcher* self, EventHandler* handler) {
    if (handler->nextAll) handler->nextAll->prevAll = handler->prevAll;
    if (handler->prevAll) handler->prevAll->nextAll = handler->nextAll;
    if (self->lastAll == handler) self->lastAll = handler->prevAll;
    handler->nextAll = 0;
    handler->prevAll = 0;
}

// Sends an event to one handler, or without one to every handler registered for a group of the event.
void CEventDispatcher__Send(CEventDispatcher* self, int id, void* data, CActor* sender, EventHandler* receiver) {
    if (receiver) {
        receiver->HandleEvent(id, data, sender);
        return;
    }
    U32 groups = id & self->allowedGroups;
    if (groups & self->usedGroups) {
        if ((groups & self->singleGroups) == groups) {
            int i = self->lowestBit;
            U32 group = self->lowestGroup;
            // The address of self->single[i]; the code depends on the order of the sum.
            char* address = (char*)(i * sizeof(self->single[0]) + 0x20);
            address += (int)self;
            GP(EventHandler)* single = (GP(EventHandler)*)address;
            for (; i <= self->highestBit; single++, i++, group <<= 1) {
                if (groups & group) {
                    (*single)->HandleEvent(id, data, sender);
                    groups ^= group;
                    if (groups == 0) break;
                }
            }
        } else {
            for (EventHandler* handler = self->first; handler; handler = handler->next)
                if (handler->groups & groups) handler->HandleEvent(id, data, sender);
        }
    }
}

// Sends an event to an actor, or without one to the groups of the event.
void CEventDispatcher__SendTo(CEventDispatcher* self, int id, void* data, CActor* sender, CActor* receiver) {
    if (!receiver) {
        CEventDispatcher__Send(self, id, data, sender, 0);
        return;
    }
    if (IsType(receiver, kClass_Simple)) {
        EventHandler& handler = *(CSimple*)receiver;
        CEventDispatcher__Send(self, id, data, sender, &handler);
    } else if (self->resolve) {
        EventHandler* handler = self->resolve(receiver);
        if (handler) CEventDispatcher__Send(self, id, data, sender, handler);
    }
}

// Sends an event to every handler, registered or not.
void CEventDispatcher__SendToAll(CEventDispatcher* self, int id, void* data, CActor* sender) {
    for (EventHandler* handler = self->lastAll; handler; handler = handler->prevAll) handler->HandleEvent(id, data, sender);
}
}
