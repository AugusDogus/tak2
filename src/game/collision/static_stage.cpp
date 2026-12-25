// The static scenery as an entity (CStageStatic): its shapes are the static boxes near the entity that asks.
// The functions are virtuals of the class, see game/collision.h.
#include "game/functions.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/pool.h"

static inline StaticBoxArray* NewBoxes(MarkPool* pool)
{
    if (pool) return new (pool) StaticBoxArray(pool);
    return new StaticBoxArray(5);
}
static inline void SetSegment(RectXZ& r, const Vec3f& start, const Vec3f& dir)
{
    if (!(dir.x < 0.0f)) {
        r.minX = start.x;
        r.maxX = start.x + dir.x;
    } else {
        r.minX = start.x + dir.x;
        r.maxX = start.x;
    }
    if (!(dir.z < 0.0f)) {
        r.minZ = start.z;
        r.maxZ = start.z + dir.z;
    } else {
        r.minZ = start.z + dir.z;
        r.maxZ = start.z;
    }
}
// Makes the volume a rectangle on the ground plane.
static inline void Flatten(StageVolume* volume)
{
    if (!volume->kind) return;
    switch (volume->kind) {
    case StageVolume::kSegment:
        SetSegment(volume->rect, volume->start, volume->delta);
        break;
    case StageVolume::kBox:
        Rect__SetFromAabbXZ(&volume->rect, &volume->box);
        break;
    }
}
static inline bool Collect(FoundBoxes* found, TerrainQuadtree* tree, StageVolume* volume)
{
    found->boxes = NewBoxes(found->pool);
    if (!found->boxes) return false;
    found->boxes->count = 0;
    if (volume->kind == StageVolume::kSegment) {
        for (; tree; tree = tree->next) TerrainQuadtree__QueryLine(tree, found->boxes, &volume->start, &volume->delta);
    } else {
        Flatten(volume);
        for (; tree; tree = tree->next) TerrainQuadtree__QueryRect(tree, found->boxes, &volume->rect);
    }
    found->current = -1;
    return true;
}

// Collects the boxes near the other entity; 0 if it has no bounds.
CollisionInterface* CStageStatic::GetCollisionInterface(CStageEntity* other)
{
    StageVolume volume;
    if (!other || !other->GetStageVolume(&volume) || !Collect(&found, parts.head, &volume)) return 0;
    CollisionInterface& node = *this;
    return &node;
}

// Frees the list of boxes.
int CStageStatic::EndCollision(Contact* contact)
{
    FoundBoxes* found = &this->found;
    if (found->boxes) PoolDelete(found->boxes);
    found->boxes = 0;
    return 1;
}

// Moves on to the next box; 0 behind the last one.
CollisionInterface* CStageStatic::NextChild()
{
    FoundBoxes* found = &this->found;
    FoundBoxes* next = 0;
    if (++found->current < found->boxes->Count()) next = found;
    return next;
}

// The current box.
void* FoundBoxes::GetCollisionShape() { return (*boxes)[current]; }

// Draws the boxes of the contact.
void CStageStatic::DebugDraw(Contact* contact)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) CollisionShape__DebugDraw(touch->b, 5);
}

const char* CStageStatic::GetTypeName() { return "Static"; }
