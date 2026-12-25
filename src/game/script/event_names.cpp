// Names of the events for the scripts. A name that is not known yet gets the next free id.
#define OWNS_8028B854
#include "game/functions.h"
#include "game/events.h"

extern "C" {
EventName* EventNameRegistry__AllocateId(EventNameRegistry* registry, const char* name);
EventName* EventNameRegistry__Insert(EventNameRegistry* registry, const char* name, int id);
EventName* EventNameRegistry__FindById(EventNameRegistry* registry, int id);

// Constructor of the registry; EventNameRegistry__Initialize does the rest.
void EventNameRegistry__Construct(EventNameRegistry* registry)
{
    registry->initialised = 0;
}

// New names get the ids from firstId to lastId.
void EventNameRegistry__Initialize(EventNameRegistry* registry, int firstId, int lastId, int emptyNameId)
{
    registry->firstId = firstId;
    registry->lastId = lastId;
    registry->emptyNameId = emptyNameId;
    registry->first = 0;
    registry->nextId = firstId;
    registry->initialised = 1;
}

// The id of a name, which is added if it is new. A null pointer, -1 and "" count as the empty name.
// The original does not check whether there is an id left for a new name.
int EventNameRegistry__ResolveId(EventNameRegistry* registry, const char* name)
{
    EventName* entry = registry->first;
    if (!name || name == (const char*)-1 || !strlen(name)) return registry->emptyNameId;
    for (; entry; entry = entry->next)
        if (!strcmp(name, entry->name)) break;
    if (!entry) entry = EventNameRegistry__AllocateId(registry, name);
    return entry->id;
}

void EventNameRegistry__Clear(EventNameRegistry* registry)
{
    EventName* entry = registry->first;
    while (entry) {
        EventName* next = entry->next;
        MemFree(entry);
        entry = next;
    }
    int firstId = registry->firstId;
    registry->first = 0;
    registry->nextId = firstId;
}

// Adds a name with a fixed id.
void EventAddName(EventNameRegistry* registry, const char* name, int id)
{
    EventNameRegistry__Insert(registry, name, id);
}

// Adds a name with the next id that is not in use; 0 if there is none left.
EventName* EventNameRegistry__AllocateId(EventNameRegistry* registry, const char* name)
{
    int id = registry->nextId;
    int found = 0;
    do {
        if (!EventNameRegistry__FindById(registry, id)) found = 1;
        else id++;
    } while (!found);
    if (id > registry->lastId) return 0;
    registry->nextId = id + 1;
    return EventNameRegistry__Insert(registry, name, id);
}

EventName* EventNameRegistry__Insert(EventNameRegistry* registry, const char* name, int id)
{
    EventName* entry = (EventName*)MemAlloc(strlen(name) + 1 + sizeof(EventName), 8);
    if (entry) {
        entry->id = id;
        strcpy(entry->name, name);
        entry->next = registry->first;
        registry->first = entry;
    }
    return entry;
}

EventName* EventNameRegistry__FindById(EventNameRegistry* registry, int id)
{
    EventName* entry = registry->first;
    while (entry && entry->id != id) entry = entry->next;
    return entry;
}
}
