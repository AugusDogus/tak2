// The constructor of the LevelObjectList, which holds the lens flare and the light glows of a level.
#include "game/functions.h"
#include "game/world.h"

// The list does not own its objects.
LevelObjectList::LevelObjectList() : List<LevelObject>(0) {}
