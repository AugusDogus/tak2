// The constructor of the LevelObjectList, which holds the lens flare and the light glows of a level.
#define OWNS_802F1B10
#include "game/functions.h"
#include "game/light.h"
#include "game/list.h"

inline void* operator new(unsigned, void* p) { return p; }

// The list does not own its objects.
extern "C" List<LevelObject>* LevelObjectList__Construct(List<LevelObject>* self) { return new (self) List<LevelObject>(0); }
