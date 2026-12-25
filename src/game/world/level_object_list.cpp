// The list of the level objects that are drawn each frame, such as the light glows and the lens flare (CWorld::levelObjects).
#define OWNS_802F5764
#include "game/functions.h"
#include "game/light.h"
#include "game/list.h"

extern "C" {
void LevelObjectList__Destroy(List<LevelObject>* self, int flags)
{
    self->~List<LevelObject>();
    if (flags & 1) ::operator delete(self);
}

// Adds an object at the end; 0 if there is none.
int LevelObjectList__Add(List<LevelObject>* self, LevelObject* object)
{
    if (!object) return 0;
    self->AddTail(object);
    return 1;
}

// Takes an object out without deleting it; 0 if there is none.
int LevelObjectList__Remove(List<LevelObject>* self, LevelObject* object)
{
    if (!object) return 0;
    self->Remove(object);
    return 1;
}

// Draws all objects.
void LevelObjectList__UpdateAll(List<LevelObject>* self, const Mtx44& view)
{
    for (LevelObject* o = self->head; o; o = o->next) o->Draw(view);
}
}
