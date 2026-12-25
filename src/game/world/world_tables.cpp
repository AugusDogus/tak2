// Two tables of the world: the first names of events for the level data, and the goals of the persistent data.
#include "game/events.h"
#include "game/save.h"
#include "game/inline/query_children.h"

EventNameEntry gDefaultEventNames[] = {
    { "SpawnGremlin", EVENT_TO_ACTORS | EVENT_SPAWN_GREMLIN },
    { "Go", EVENT_TO_ACTORS | EVENT_GO },
    { "Stop", EVENT_TO_ACTORS | EVENT_STOP },
    { "NewState", EVENT_TO_ACTORS | EVENT_NEW_STATE },
    { "Activate", EVENT_TO_ACTORS | EVENT_ACTIVATE },
    { "Deactivate", EVENT_TO_ACTORS | EVENT_DEACTIVATE },
    { 0, -1 }
};

// The game has no goals, only the row that ends the table.
PersistentGoal kPersistentGoals[] = {
    { "-1", -1, 0, 0, { 0, 0 }, "", "", "", 1, 0, 0, 0 }
};
