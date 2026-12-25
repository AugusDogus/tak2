// The static scenery as an entity (CStageStatic): its shapes are the static boxes near the entity that asks.
// The functions are virtuals of the class, see game/entity.h.
#define OWNS_802304E4
#include "game/functions.h"
#include "game/collision.h"
#include "game/entity.h"
#include "game/pool.h"

typedef PooledArray<GP(StaticBox)> StaticBoxArray;

// CStageStatic from 0x4C on: the shape node that gives out the boxes found, vtable 0x8037FCE8.
class FoundBoxes : public CollisionInterface {
public:
    GP(MarkPool) pool;          // 0x04
    GP(StaticBoxArray) boxes;   // 0x08
    S32 current;                // 0x0C: -1 before the first box
};
SIZE_CHECK(FoundBoxes, 0x10);

extern "C" {
void TerrainQuadtree__QueryLine(TerrainQuadtree* self, StaticBoxArray* out, const Vec3f* start, const Vec3f* dir);
void TerrainQuadtree__QueryRect(TerrainQuadtree* self, StaticBoxArray* out, const RectXZ* rect);
void CollisionShape__DebugDraw(CollisionShape* shape, int color);
}

static inline FoundBoxes* Found(CStageStatic* stage) { return (FoundBoxes*)&stage->unk_4C; }

static inline StaticBoxArray* NewArray(MarkPool* pool)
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
    case 1:
        SetSegment(*(RectXZ*)&volume->x0, volume->start, volume->delta);
        break;
    case 2:
        Rect__SetFromAabbXZ(&volume->x0, &volume->lo.x);
        break;
    }
}
static inline bool Collect(FoundBoxes* found, TerrainQuadtree* tree, StageVolume* volume)
{
    found->boxes = NewArray(found->pool);
    if (!found->boxes) return false;
    found->boxes->count = 0;
    if (volume->kind == 1) {
        for (; tree; tree = tree->next) TerrainQuadtree__QueryLine(tree, found->boxes, &volume->start, &volume->delta);
    } else {
        Flatten(volume);
        for (; tree; tree = tree->next) TerrainQuadtree__QueryRect(tree, found->boxes, (RectXZ*)&volume->x0);
    }
    found->current = -1;
    return true;
}

extern "C" {
// StageEntity_v01: collects the boxes near the other entity; 0 if it has no bounds.
CollisionInterface* CStageStatic__GetCollisionInterface(CStageStatic* self, CStageEntity* other)
{
    StageVolume volume;
    if (!other || !other->StageEntity_v00(&volume) || !Collect(Found(self), self->parts, &volume)) return 0;
    CollisionInterface& node = *self;
    return &node;
}

// StageEntity_v02: frees the list of boxes.
int CStageStatic__EndCollision(CStageStatic* self, Contact* contact)
{
    FoundBoxes* found = Found(self);
    if (found->boxes) PoolDelete(found->boxes);
    found->boxes = 0;
    return 1;
}

// CollisionInterface_v03: moves on to the next box; 0 behind the last one.
CollisionInterface* CStageStatic__NextBox(CStageStatic* self)
{
    FoundBoxes* found = Found(self);
    FoundBoxes* next = 0;
    if (++found->current < found->boxes->Count()) next = found;
    return next;
}

// CollisionInterface_v00 of the found boxes: the current box.
void* StaticBoxIterator__GetShape(FoundBoxes* self) { return (*self->boxes)[self->current]; }

// StageEntity_v03: draws the boxes of the contact.
void CStageStatic__DebugDraw(CStageStatic* self, Contact* contact)
{
    for (Touch* touch = contact->touches; touch; touch = touch->next) CollisionShape__DebugDraw(touch->b, 5);
}

// GetTypeName
const char* CStageStatic__GetTypeName() { return "Static"; }
}
