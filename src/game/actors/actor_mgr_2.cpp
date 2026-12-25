// CActorMgr: which lists an actor is in, and the update of all actors in a frame.
#define OWNS_80253DD4
#include "game/functions.h"
#include "game/actor_mgr.h"
#include "game/collision.h"
#include "game/engine.h"
#include "game/entity.h"
#include "game/pool.h"
#include "game/query.h"
#include "game/ring.h"

// Sections of the profiler, registered as "Stage profile: ADVANCE" and so on.
enum StageProfile {
    PROFILE_STAGE_ADVANCE = 0x12,
    PROFILE_STAGE_BEGIN_FRAME = 0x13,
    PROFILE_STAGE_BUILD_CLUSTER = 0x14,
    PROFILE_STAGE_PROTAGONIST = 0x15,
    PROFILE_STAGE_FIRST_SCATTER = 0x16,
    PROFILE_STAGE_CLUSTER = 0x17,
    PROFILE_STAGE_LAST_SCATTER = 0x18,
    PROFILE_STAGE_NON_PROTAGONIST = 0x19,
    PROFILE_STAGE_ANIMATE = 0x1A,
    PROFILE_STAGE_GARBAGE = 0x1F,
    PROFILE_STAGE_END_FRAME = 0x21
};

inline void* operator new(unsigned, void* p) { return p; }

extern "C" {
int fn_80257860(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void fn_80257F24(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry);
void fn_802585E4(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent);
}

// ---- Entries of the actors in the quadtree ----

static inline void SetRect(RectXZ& r, float minX, float minZ, float maxX, float maxZ)
{
    r.minX = minX;
    r.minZ = minZ;
    r.maxX = maxX;
    r.maxZ = maxZ;
}
// The array of all entries and its flag.
static inline RingRef<SpatialEntry>* Entries(SpatialTree* tree) { return (RingRef<SpatialEntry>*)&tree->all; }
static inline void InitEntry(SpatialEntry* entry, CActor* actor)
{
    SetRect(entry->rect, 0.0f, 0.0f, 0.0f, 0.0f);
    entry->node = 0;
    entry->entity = actor;
}
static inline int IsNull(void* p) { return p == 0; }
// Gives an actor its entry. CActorMgr_Advance puts it into the tree. Without IsNull and the last line the registers differ.
static inline void AddEntry(SpatialTree* tree, CActor* actor)
{
    void* node = tree->entryPool.Alloc();
    SpatialEntry* entry = (SpatialEntry*)node;
    if (IsNull(entry)) return;
    InitEntry(entry, actor);
    Entries(tree)->Add(entry);
    entry = 0;
}
// Takes the entry of an actor out of the tree and frees it.
static inline void RemoveEntry(SpatialTree* tree, CActor* actor)
{
    int count = Entries(tree)->Count();
    for (int i = 0; i < count; i++) {
        SpatialEntry* entry = tree->all->Get(i);
        if (entry->entity == actor) {
            if (entry->node) {
                entry->node->entries.Remove(entry);
                entry->node = 0;
            }
            tree->entryPool.Free(entry);
            Entries(tree)->Delete(i);
            return;
        }
    }
}

// ---- Steps of the quadtree for its root, as in collision/spatial_tree.cpp ----

static inline float MidX(const RectXZ& r) { return (r.minX + r.maxX) * 0.5f; }
static inline float MidZ(const RectXZ& r) { return (r.minZ + r.maxZ) * 0.5f; }
static inline float Width(const RectXZ& r) { return r.maxX - r.minX; }
static inline float Depth(const RectXZ& r) { return r.maxZ - r.minZ; }
static inline float Area(const RectXZ& r) { return Width(r) * Depth(r); }
static inline bool Contains(const RectXZ& r, const RectXZ& part)
{
    return part.minX >= r.minX && part.maxX <= r.maxX && part.minZ >= r.minZ && part.maxZ <= r.maxZ;
}

// Quadrant of the node with the middle of a rectangle: 0 has high x and high z, then counterclockwise.
static inline int Quadrant(const SpatialNode* node, const RectXZ& r)
{
    float midX = MidX(node->rect);
    float x = MidX(r);
    float midZ = MidZ(node->rect);
    float z = MidZ(r);
    if (x > midX) {
        if (z > midZ) return 0;
        return 3;
    }
    if (z > midZ) return 1;
    return 2;
}
// Rectangle of a child, half as wide as the node. Its middle is only an eighth of the width away from the middle of the
// node, so the four children overlap and do not reach the border.
static inline RectXZ ChildRect(const SpatialNode* node, int quadrant)
{
    float half = (node->rect.maxX - node->rect.minX) * 0.5f;
    float x, z;
    switch (quadrant) {
    case 0:
        x = MidX(node->rect) + half * 0.25f;
        z = MidZ(node->rect) + half * 0.25f;
        break;
    case 1:
        x = MidX(node->rect) - half * 0.25f;
        z = MidZ(node->rect) + half * 0.25f;
        break;
    case 2:
        x = MidX(node->rect) - half * 0.25f;
        z = MidZ(node->rect) - half * 0.25f;
        break;
    case 3:
        x = MidX(node->rect) + half * 0.25f;
        z = MidZ(node->rect) - half * 0.25f;
        break;
    }
    float reach = half * 0.5f;
    RectXZ r;
    SetRect(r, x - reach, z - reach, x + reach, z + reach);
    return r;
}
// The list of a node does not own its entries, unlike a List made by its default constructor.
struct EmptyNode {
    RectXZ rect;
    struct EntryList {
        GP(SpatialEntry) head;
        GP(SpatialEntry) tail;
        S32 owns;
        S32 count;

        EntryList() { tail = 0; head = 0; owns = 0; count = 0; }
    } entries;
    GP(SpatialNode) children[4];
};
static inline SpatialNode* NewNode(NodePool<SpatialNode>* pool)
{
    void* node = pool->Alloc();
    if (!node) return 0;
    return (SpatialNode*)new (node) EmptyNode;
}
// A new node without children; 0 if it would be smaller than minArea.
static inline SpatialNode* CreateNode(NodePool<SpatialNode>* pool, const RectXZ& r, float minArea)
{
    if (Area(r) < minArea) return 0;
    SpatialNode* node = NewNode(pool);
    if (!node) return 0;
    SetRect(node->rect, r.minX, r.minZ, r.maxX, r.maxZ);
    node->children[3] = 0;
    node->children[2] = 0;
    node->children[1] = 0;
    node->children[0] = 0;
    return node;
}
// One level of fn_80257860.
static inline int Insert(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (Contains(r, entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) return fn_80257860(node->children[quadrant], pool, minArea, entry);
    }
    entry->node = node;
    node->entries.AddTail(entry);
    return 1;
}
// One level of fn_80257F24.
static inline void Sink(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialEntry* entry)
{
    int quadrant = Quadrant(node, entry->rect);
    RectXZ r = ChildRect(node, quadrant);
    if (Contains(r, entry->rect)) {
        if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
        if (node->children[quadrant]) {
            fn_80257F24(node->children[quadrant], pool, minArea, entry);
            return;
        }
    }
    entry->node = node;
    node->entries.AddTail(entry);
}
// Hands an entry that has left the rectangle of its node to the parent.
static inline int Leave(SpatialNode* node, SpatialNode* parent, SpatialEntry* entry)
{
    if (!Contains(node->rect, entry->rect) && parent) {
        node->entries.Remove(entry);
        entry->node = parent;
        parent->entries.AddTail(entry);
        return 1;
    }
    return 0;
}
// A macro because an inline function computes the result first and tests it after that.
#define IS_UNUSED(node) \
    (!node->children[0] && !node->children[1] && !node->children[2] && !node->children[3] && !node->entries.head)
// NodePool::Free would run the destructor of the node.
static inline void FreeNode(NodePool<SpatialNode>* pool, SpatialNode* node)
{
    pool->Link(node)->next = pool->Link(pool->head);
    pool->head = node;
}
// One level of fn_802585E4.
static inline void Rebalance(SpatialNode* node, NodePool<SpatialNode>* pool, float minArea, SpatialNode* parent)
{
    if (node->children[0]) fn_802585E4(node->children[0], pool, minArea, node);
    if (node->children[1]) fn_802585E4(node->children[1], pool, minArea, node);
    if (node->children[2]) fn_802585E4(node->children[2], pool, minArea, node);
    if (node->children[3]) fn_802585E4(node->children[3], pool, minArea, node);
    SpatialEntry* next;
    for (SpatialEntry* entry = node->entries.head; entry; entry = next) {
        next = entry->next;
        if (Leave(node, parent, entry)) continue;
        int quadrant = Quadrant(node, entry->rect);
        RectXZ r = ChildRect(node, quadrant);
        if (Contains(r, entry->rect)) {
            if (!node->children[quadrant]) node->children[quadrant] = CreateNode(pool, r, minArea);
            if (node->children[quadrant]) {
                node->entries.Remove(entry);
                Sink(node->children[quadrant], pool, minArea, entry);
            }
        }
    }
    SpatialNode* child = node->children[0];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[0] = 0;
    }
    child = node->children[1];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[1] = 0;
    }
    child = node->children[2];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[2] = 0;
    }
    child = node->children[3];
    if (child && IS_UNUSED(child)) {
        FreeNode(pool, child);
        node->children[3] = 0;
    }
}

// StageVolume with its rectangle as a RectXZ.
struct EntityBounds {
    S32 kind;
    RectXZ rect;
    Vec3f start;
    Vec3f delta;
    Vec3f lo, hi;

    // Computes the rectangle from the segment or the box.
    void Flatten()
    {
        float* box = &lo.x;
        switch (kind) {
        case 1: {
            RectXZ& r = rect;
            const Vec3f& from = start;
            const Vec3f& way = delta;
            if (way.x >= 0.0f) {
                r.minX = from.x;
                r.maxX = from.x + way.x;
            } else {
                r.minX = from.x + way.x;
                r.maxX = from.x;
            }
            if (way.z >= 0.0f) {
                r.minZ = from.z;
                r.maxZ = from.z + way.z;
            } else {
                r.minZ = from.z + way.z;
                r.maxZ = from.z;
            }
            break;
        }
        case 2:
            Rect__SetFromAabbXZ(&rect.minX, box);
            break;
        }
    }
    const RectXZ& Rect()
    {
        Flatten();
        return rect;
    }
};
SIZE_CHECK(EntityBounds, 0x44);
static inline void SetRect(SpatialEntry* entry, const RectXZ& r) { SetRect(entry->rect, r.minX, r.minZ, r.maxX, r.maxZ); }
static inline int HasLayer(U32 layers, U32 layer)
{
    int has = 1;
    if (!(layers & layer)) has = 0;
    return has;
}
// Whether the masks of an entity let the collision queries see it.
static inline int IsVisibleToQueries(const CStageEntity* entity)
{
    return (HasLayer(entity->includeMask.v, kLayer20000000.v) || HasLayer(entity->includeLacking.v, ~kLayer20000000.v))
        && !HasLayer(entity->excludeMask.v, kLayer20000000.v) && !HasLayer(entity->excludeLacking.v, ~kLayer20000000.v);
}
// Puts an entry into the tree or takes it out.
static inline void SetInTree(SpatialTree* tree, SpatialEntry* entry, int inTree)
{
    if (inTree) {
        if (!entry->node) Insert(tree, &tree->nodePool, tree->minArea, entry);
    } else if (entry->node) {
        entry->node->entries.Remove(entry);
        entry->node = 0;
    }
}
// Reads the bounds of all entities and brings the tree up to date.
static inline void UpdateTree(GP(SpatialTree)* tree)
{
    const RingRef<SpatialEntry>& entries = *Entries(*tree);
    int count = entries.Count();
    for (int i = 0; i < count; i++) {
        SpatialEntry* entry = entries.Get(i);
        EntityBounds volume;
        EntityBounds* bounds = &volume;
        int hasBounds = entry->entity->StageEntity_v00((StageVolume*)bounds);
        SetRect(entry, bounds->Rect());
        int inTree = 0;
        if (hasBounds && IsVisibleToQueries(entry->entity)) inTree = 1;
        SetInTree(*tree, entry, inTree);
    }
    Rebalance(*tree, &(*tree)->nodePool, (*tree)->minArea, 0);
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
    fn_80246A6C((char*)&self->physics);
    fn_8023E12C(&self->asleepProtagonists);
    fn_8023E12C(&self->asleepNonProtagonists);
    fn_8023E12C(&self->activeProtagonists);
    fn_8023E12C(&self->activeNonProtagonists);
    fn_8023E12C(&self->protagonists);
    fn_8023E12C(&self->nonProtagonists);
    fn_8023E12C(&self->all);
}

// Adds an active actor that collides with others.
void Cast__AddProtagonist(CActorMgr* self, CProtagonist* actor)
{
    fn_8023DEF8(&self->all, actor);
    fn_8023DEF8(&self->protagonists, actor);
    fn_8023DEF8(&self->activeProtagonists, actor);
    fn_80246AA8(&self->physics, actor);
}

// Adds an active actor that moves without collision.
void fn_80253E94(CActorMgr* self, CActor* actor)
{
    fn_8023DEF8(&self->all, actor);
    fn_8023DEF8(&self->nonProtagonists, actor);
    fn_8023DEF8(&self->activeNonProtagonists, actor);
}

// The actor wakes up at the next fn_80253F28.
void fn_80253EE0(CActorMgr* self, CActor* actor) { fn_8023DEF8(&self->toWake, actor); }

// The actor goes to sleep at the next fn_80253F28.
void fn_80253F04(CActorMgr* self, CActor* actor) { fn_8023DEF8(&self->toSleep, actor); }

// Moves the actors in toSleep and toWake to the asleep and the active lists. Queries see a protagonist only while it is
// awake, because the quadtree has no entry for it otherwise.
void fn_80253F28(CActorMgr* self)
{
    ActorListNode* node = 0;
    while ((node = self->toSleep.Next(node)) != 0) {
        CActor* actor = node->actor;
        if (fn_8023E000(&self->activeNonProtagonists, actor, &self->asleepNonProtagonists)) continue;
        fn_8023E000(&self->activeProtagonists, actor, &self->asleepProtagonists);
        fn_80246D68((char*)&self->physics, actor);
        RemoveEntry(gCollision->entities, actor);
    }
    fn_8023E12C(&self->toSleep);
    while ((node = self->toWake.Next(node)) != 0) {
        CActor* actor = node->actor;
        if (fn_8023E000(&self->asleepNonProtagonists, actor, &self->activeNonProtagonists)) continue;
        if (Contains(&self->activeNonProtagonists, actor)) continue;
        fn_8023E000(&self->asleepProtagonists, actor, &self->activeProtagonists);
        fn_80246AA8(&self->physics, actor);
        AddEntry(gCollision->entities, actor);
    }
    fn_8023E12C(&self->toWake);
}

// Makes an actor collide with others.
void fn_80254690(CActorMgr* self, CActor* actor)
{
    fn_8023E000(&self->nonProtagonists, actor, &self->protagonists);
    if (fn_8023E000(&self->asleepNonProtagonists, actor, &self->asleepProtagonists)) return;
    fn_8023E000(&self->activeNonProtagonists, actor, &self->activeProtagonists);
    fn_80246AA8(&gActorMgr->physics, actor);
    AddEntry(gCollision->entities, actor);
}

// Makes an actor move without collision.
void fn_80254B64(CActorMgr* self, CActor* actor)
{
    fn_8023E000(&self->protagonists, actor, &self->nonProtagonists);
    if (fn_8023E000(&self->asleepProtagonists, actor, &self->asleepNonProtagonists)) return;
    fn_8023E000(&self->activeProtagonists, actor, &self->activeNonProtagonists);
    fn_80246D68((char*)&gActorMgr->physics, actor);
    RemoveEntry(gCollision->entities, actor);
}

// ---- Update ----

// Updates all actors: first those that collide, group by group, then the others. The quadtree follows at the end.
void CActorMgr_Advance(CActorMgr* self)
{
    Profiler_Start(PROFILE_STAGE_ADVANCE);
    Profiler_Start(PROFILE_STAGE_BEGIN_FRAME);
    self->all.ActorList_v01();
    fn_80253F28(self);
    Profiler_Stop(PROFILE_STAGE_BEGIN_FRAME);
    Profiler_Start(PROFILE_STAGE_BUILD_CLUSTER);
    fn_80246FB4(&self->physics, gTime.smoothDt);
    Profiler_Stop(PROFILE_STAGE_BUILD_CLUSTER);
    Profiler_Start(PROFILE_STAGE_PROTAGONIST);
    Profiler_Start(PROFILE_STAGE_FIRST_SCATTER);
    Others(self)->ActorList_v02();
    Profiler_Stop(PROFILE_STAGE_FIRST_SCATTER);
    Profiler_Start(PROFILE_STAGE_CLUSTER);
    ProtagonistSubgroup* group;
    for (group = self->physics.subgroups.head; group; group = group->next) group->ActorList_v02();
    Profiler_Stop(PROFILE_STAGE_CLUSTER);
    Profiler_Start(PROFILE_STAGE_LAST_SCATTER);
    Avatars(self)->ActorList_v02();
    Profiler_Stop(PROFILE_STAGE_LAST_SCATTER);
    Profiler_Stop(PROFILE_STAGE_PROTAGONIST);
    Profiler_Start(PROFILE_STAGE_NON_PROTAGONIST);
    self->activeNonProtagonists.ActorList_v02();
    Profiler_Stop(PROFILE_STAGE_NON_PROTAGONIST);
    Profiler_Start(PROFILE_STAGE_END_FRAME);
    self->all.ActorList_v03();
    Profiler_Stop(PROFILE_STAGE_END_FRAME);
    Profiler_Start(PROFILE_STAGE_ANIMATE);
    Others(self)->ActorList_v04();
    for (group = self->physics.subgroups.head; group; group = group->next) group->ActorList_v04();
    Avatars(self)->ActorList_v04();
    self->asleepProtagonists.ActorList_v04();
    self->nonProtagonists.ActorList_v04();
    Profiler_Stop(PROFILE_STAGE_ANIMATE);
    Profiler_Start(PROFILE_STAGE_GARBAGE);
    fn_80253F28(self);
    fn_8023E3A4(&self->all);
    Profiler_Stop(PROFILE_STAGE_GARBAGE);
    UpdateTree(&gCollision->entities);
    Profiler_Stop(PROFILE_STAGE_ADVANCE);
}
}
