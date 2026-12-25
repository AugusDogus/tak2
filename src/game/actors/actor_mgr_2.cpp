// CActorMgr: which lists an actor is in, and the update of all actors in a frame.
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/collision.h"
#include "game/spatial_tree.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/ring.h"

// The rectangle of the bounds, computed from the segment or the box.
static inline const RectXZ& Flatten(StageVolume* bounds)
{
    const Aabb* box = &bounds->box;
    switch (bounds->kind) {
    case StageVolume::kSegment: {
        RectXZ& r = bounds->rect;
        const Vec3f& start = bounds->start;
        const Vec3f& delta = bounds->delta;
        if (delta.x >= 0.0f) {
            r.minX = start.x;
            r.maxX = start.x + delta.x;
        } else {
            r.minX = start.x + delta.x;
            r.maxX = start.x;
        }
        if (delta.z >= 0.0f) {
            r.minZ = start.z;
            r.maxZ = start.z + delta.z;
        } else {
            r.minZ = start.z + delta.z;
            r.maxZ = start.z;
        }
        break;
    }
    case StageVolume::kBox:
        Rect__SetFromAabbXZ(&bounds->rect, box);
        break;
    }
    return bounds->rect;
}
static inline void SetRect(SpatialEntry* entry, const RectXZ& r) { entry->rect.Set(r.minX, r.minZ, r.maxX, r.maxZ); }
static inline int HasLayer(U32 layers, U32 layer)
{
    int has = 1;
    if (!(layers & layer)) has = 0;
    return has;
}
// Whether the masks of an entity let the collision queries see it.
static inline int IsVisibleToQueries(const CStageEntity* entity)
{
    return (HasLayer(entity->includeMask.v, kLayerQueries.v) || HasLayer(entity->includeLacking.v, ~kLayerQueries.v))
        && !HasLayer(entity->excludeMask.v, kLayerQueries.v) && !HasLayer(entity->excludeLacking.v, ~kLayerQueries.v);
}
// Puts an entry into the tree or takes it out.
static inline void SetInTree(SpatialTree* tree, SpatialEntry* entry, int inTree)
{
    if (inTree) {
        if (!entry->node) SpatialTree__InsertEntry(tree, &tree->nodePool, tree->minArea, entry);
    } else if (entry->node) {
        entry->node->entries.Remove(entry);
        entry->node = 0;
    }
}
// Reads the bounds of all entities and brings the tree up to date.
static inline void UpdateTree(GP(SpatialTree)* tree)
{
    const RingRef<SpatialEntry>& entries = (*tree)->all;
    int count = entries.Count();
    for (int i = 0; i < count; i++) {
        SpatialEntry* entry = entries.Get(i);
        StageVolume volume;
        StageVolume* bounds = &volume;
        int hasBounds = entry->entity->GetStageVolume(bounds);
        SetRect(entry, Flatten(bounds));
        int inTree = 0;
        if (hasBounds && IsVisibleToQueries(entry->entity)) inTree = 1;
        SetInTree(*tree, entry, inTree);
    }
    SpatialTree__Rebalance(*tree, &(*tree)->nodePool, (*tree)->minArea, 0);
}

static inline int Contains(const ActorList* list, const CActor* actor)
{
    for (ActorListNode* node = list->head; node; node = node->next)
        if (actor == node->actor) return 1;
    return 0;
}
// Through a pointer: the calls for these two go through the vtable.
static inline ActorList* Others(CActorMgr* self) { return &self->physics.others; }
static inline ActorList* Avatars(CActorMgr* self) { return &self->physics.avatars; }

extern "C" {
// ---- Lists ----

// Empties all lists but toWake and toSleep.
void Cast__Clear(CActorMgr* self)
{
    ProtagonistGroup__Clear(&self->physics);
    ActorList__Clear(&self->asleepProtagonists);
    ActorList__Clear(&self->asleepNonProtagonists);
    ActorList__Clear(&self->activeProtagonists);
    ActorList__Clear(&self->activeNonProtagonists);
    ActorList__Clear(&self->protagonists);
    ActorList__Clear(&self->nonProtagonists);
    ActorList__Clear(&self->all);
}

// Adds an active actor that collides with others.
void Cast__AddProtagonist(CActorMgr* self, CProtagonist* actor)
{
    ActorList__Add(&self->all, actor);
    ActorList__Add(&self->protagonists, actor);
    ActorList__Add(&self->activeProtagonists, actor);
    ProtagonistGroup__Add(&self->physics, actor);
}

// Adds an active actor that moves without collision.
void Cast__AddNonProtagonist(CActorMgr* self, CActor* actor)
{
    ActorList__Add(&self->all, actor);
    ActorList__Add(&self->nonProtagonists, actor);
    ActorList__Add(&self->activeNonProtagonists, actor);
}

// The actor wakes up at the next Cast__ProcessSleepQueues.
void Cast__QueueWake(CActorMgr* self, CActor* actor) { ActorList__Add(&self->toWake, actor); }

// The actor goes to sleep at the next Cast__ProcessSleepQueues.
void Cast__QueueSleep(CActorMgr* self, CActor* actor) { ActorList__Add(&self->toSleep, actor); }

// Moves the actors in toSleep and toWake to the asleep and the active lists. Queries see a protagonist only while it is
// awake, because the quadtree has no entry for it otherwise.
void Cast__ProcessSleepQueues(CActorMgr* self)
{
    ActorListNode* node = 0;
    while ((node = self->toSleep.Next(node)) != 0) {
        CActor* actor = node->actor;
        if (ActorList__MoveTo(&self->activeNonProtagonists, actor, &self->asleepNonProtagonists)) continue;
        ActorList__MoveTo(&self->activeProtagonists, actor, &self->asleepProtagonists);
        ProtagonistGroup__Remove(&self->physics, (CProtagonist*)actor);
        RemoveEntry(gCollision->entities, actor);
    }
    ActorList__Clear(&self->toSleep);
    while ((node = self->toWake.Next(node)) != 0) {
        CActor* actor = node->actor;
        if (ActorList__MoveTo(&self->asleepNonProtagonists, actor, &self->activeNonProtagonists)) continue;
        if (Contains(&self->activeNonProtagonists, actor)) continue;
        ActorList__MoveTo(&self->asleepProtagonists, actor, &self->activeProtagonists);
        ProtagonistGroup__Add(&self->physics, (CProtagonist*)actor);
        AddEntry(gCollision->entities, actor);
    }
    ActorList__Clear(&self->toWake);
}

// Makes an actor collide with others.
void Cast__ToProtagonist(CActorMgr* self, CActor* actor)
{
    ActorList__MoveTo(&self->nonProtagonists, actor, &self->protagonists);
    if (ActorList__MoveTo(&self->asleepNonProtagonists, actor, &self->asleepProtagonists)) return;
    ActorList__MoveTo(&self->activeNonProtagonists, actor, &self->activeProtagonists);
    ProtagonistGroup__Add(&gActorMgr->physics, (CProtagonist*)actor);
    AddEntry(gCollision->entities, actor);
}

// Makes an actor move without collision.
void Cast__ToNonProtagonist(CActorMgr* self, CActor* actor)
{
    ActorList__MoveTo(&self->protagonists, actor, &self->nonProtagonists);
    if (ActorList__MoveTo(&self->asleepProtagonists, actor, &self->asleepNonProtagonists)) return;
    ActorList__MoveTo(&self->activeProtagonists, actor, &self->activeNonProtagonists);
    ProtagonistGroup__Remove(&gActorMgr->physics, (CProtagonist*)actor);
    RemoveEntry(gCollision->entities, actor);
}

// ---- Update ----

// Updates all actors: first those that collide, group by group, then the others. The quadtree follows at the end.
void CActorMgr__Advance(CActorMgr* self)
{
    Profiler__Start(PROFILE_STAGE_ADVANCE);
    Profiler__Start(PROFILE_STAGE_BEGIN_FRAME);
    self->all.BeginFrame();
    Cast__ProcessSleepQueues(self);
    Profiler__Stop(PROFILE_STAGE_BEGIN_FRAME);
    Profiler__Start(PROFILE_STAGE_BUILD_CLUSTER);
    ProtagonistGroup__MakeSubgroups(&self->physics, gTime.smoothDt);
    Profiler__Stop(PROFILE_STAGE_BUILD_CLUSTER);
    Profiler__Start(PROFILE_STAGE_PROTAGONIST);
    Profiler__Start(PROFILE_STAGE_FIRST_SCATTER);
    Others(self)->Advance();
    Profiler__Stop(PROFILE_STAGE_FIRST_SCATTER);
    Profiler__Start(PROFILE_STAGE_CLUSTER);
    ProtagonistSubgroup* group;
    for (group = self->physics.subgroups.head; group; group = group->next) group->Advance();
    Profiler__Stop(PROFILE_STAGE_CLUSTER);
    Profiler__Start(PROFILE_STAGE_LAST_SCATTER);
    Avatars(self)->Advance();
    Profiler__Stop(PROFILE_STAGE_LAST_SCATTER);
    Profiler__Stop(PROFILE_STAGE_PROTAGONIST);
    Profiler__Start(PROFILE_STAGE_NON_PROTAGONIST);
    self->activeNonProtagonists.Advance();
    Profiler__Stop(PROFILE_STAGE_NON_PROTAGONIST);
    Profiler__Start(PROFILE_STAGE_END_FRAME);
    self->all.EndFrame();
    Profiler__Stop(PROFILE_STAGE_END_FRAME);
    Profiler__Start(PROFILE_STAGE_ANIMATE);
    Others(self)->UpdateModels();
    for (group = self->physics.subgroups.head; group; group = group->next) group->UpdateModels();
    Avatars(self)->UpdateModels();
    self->asleepProtagonists.UpdateModels();
    self->nonProtagonists.UpdateModels();
    Profiler__Stop(PROFILE_STAGE_ANIMATE);
    Profiler__Start(PROFILE_STAGE_GARBAGE);
    Cast__ProcessSleepQueues(self);
    ActorList__DeleteDying(&self->all);
    Profiler__Stop(PROFILE_STAGE_GARBAGE);
    UpdateTree(&gCollision->entities.tree);
    Profiler__Stop(PROFILE_STAGE_ADVANCE);
}
}
