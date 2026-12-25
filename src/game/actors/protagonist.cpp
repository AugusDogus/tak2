// CProtagonist, the actor that collides with others: its box and bone volumes, attachment to other actors, saving.
#define OWNS_8025013C
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/chain.h"
#include "game/collision.h"
#include "game/model.h"
#include "game/query.h"
#include "game/rigid_body.h"
#include "game/script.h"

extern "C" {
float fabsf(float);
int GetBoneIndex(CActor* self, const char* bone, U8* index) asm("CActor__GetBoneMatrix");
void Attacher__FreeAllForOwner_actor(CActor* owner) asm("Attacher__FreeAllForOwner");
void SetChainColliders(CActor* self, Colliders* colliders) asm("CActor__SetChainUpdateMode");
void EnterProtagonists(CActorMgr* mgr, CProtagonist* actor) asm("Cast__ToProtagonist");
void LeaveProtagonists(CActorMgr* mgr, CProtagonist* actor) asm("Cast__ToNonProtagonist");

void CProtagonist__NotifyMovedTree(CProtagonist* self);
int CProtagonist__AddBoneVolume(CProtagonist* self, Bone* bone, const Aabb* bounds);
void CProtagonist__UpdateVolumes(CProtagonist* self);
int CProtagonist__OwnSaveSize(CProtagonist* self);
}

inline void* operator new(unsigned, void* at) { return at; }

// ---- Entries of the actors in the quadtree of the collision world ----

// Entry of an entity that is in no node yet.
struct NewSpatialEntry : SpatialEntry {
    NewSpatialEntry(CStageEntity* e)
    {
        rect.minX = 0.0f;
        rect.minZ = 0.0f;
        rect.maxX = 0.0f;
        rect.maxZ = 0.0f;
        node = 0;
        entity = e;
    }
};
static inline void RemoveAt(Array<GP(SpatialEntry)>& entries, int i)
{
    // Array::RemoveAt, but its first test gives other code here.
    if (i >= 0) {
        if (i < entries.count) goto found;
        return;
    }
    i = entries.count - 1;
found:
    GP(SpatialEntry)* e = entries.data + i;
    int next = i + 1;
    int tail = entries.count - next;
    if (tail > 0) memmove(e, e + 1, tail * sizeof(*e));
    entries.count--;
    if (entries.clearOnFree) memset(entries.data + entries.count, 0, sizeof(*e));
}
// SpatialTree::all and ownsAll: the code only comes out right when they are one object.
struct SpatialEntryArray {
    GP(Array<GP(SpatialEntry)>) entries;
    S32 owns;

    int Count() const { return entries->count; }
    int Add(SpatialEntry* e) { return entries->Add(e); }
    void RemoveAt(int i)
    {
        if (owns) {
            GP(SpatialEntry)* e = entries->Slot(i);
            if (e) delete *e;
        }
        ::RemoveAt(*entries, i);
    }
};
static inline SpatialEntryArray& Entries(SpatialTree* tree) { return *(SpatialEntryArray*)&tree->all; }
static inline int IsNull(const void* p) { return p == 0; }
static inline void AddEntity(SpatialTree* tree, CStageEntity* entity)
{
    void* memory = tree->entryPool.Alloc();
    SpatialEntry* entry = (SpatialEntry*)memory;
    if (IsNull(entry)) return;
    new (entry) NewSpatialEntry(entity);
    Entries(tree).Add(entry);
    entry = 0;  // no code of its own; without it and the void pointer the code above comes out differently
}
static inline void RemoveEntity(SpatialTree* tree, CStageEntity* entity)
{
    int n = Entries(tree).Count();
    for (int i = 0; i < n; i++) {
        SpatialEntry* entry = Entries(tree).entries->Get(i);
        if (entry->entity == entity) {
            if (entry->node) {
                entry->node->entries.Remove(entry);
                entry->node = 0;
            }
            tree->entryPool.Free(entry);
            Entries(tree).RemoveAt(i);
            return;
        }
    }
}

CProtagonist::~CProtagonist()
{
    if (gCollision) RemoveEntity(gCollision->entities, this);
    Attacher__FreeAllForOwner_actor(this);
    if (volumes) CollisionVolumeSet__Destroy(volumes, 3);
    if (volumeBones) MemFree(volumeBones);
    if (volumeCenters) MemFree(volumeCenters);
}

// The smallest box around the origin that holds the bounds of the model.
static inline void SetExtents(ObbShape& box, const Aabb* bounds)
{
    Vec3f lo = Abs(bounds->lo);
    Vec3f hi = Abs(bounds->hi);
    box.box.hi = Max(lo, hi);
    box.box.lo = -box.box.hi;
}
static inline void Fit(ObbShape& box, const Aabb* bounds)
{
    if (bounds) {
        SetExtents(box, bounds);
        box.radius = box.box.hi.Length();
    }
}

// Creates the instance, fits the box to its model and puts the actor into the collision world.
int CProtagonist::Actor_v07(ModelRef* model)
{
    if (!CActor::Actor_v07(model)) return 0;
    if (ts->GetModel(0.0f)) Fit(box, &ts->GetModel(0.0f)->box);
    AddEntity(gCollision->entities, this);
    chainLayers = kLayerNone;
    return 1;
}

void CProtagonist::Actor_v15(F32 dt)
{
    Protagonist_v25(dt);
    Protagonist_v26(dt);
    Protagonist_v27(dt);
}

// Tells the actors that stand on this one that it has moved.
extern "C" void CProtagonist__NotifyAttached(CProtagonist* self)
{
    ProtagonistNode* node = self->groupNode;
    if (node) {
        CProtagonist* child = node->links.child;
        if (child) CProtagonist__NotifyMovedTree(child);
    }
}

// The same for this actor, its later siblings and everything that stands on them.
extern "C" void CProtagonist__NotifyMovedTree(CProtagonist* self)
{
    self->Protagonist_v44();
    if (self->groupNode) {
        CProtagonist* next = self->groupNode->links.next;
        if (next) CProtagonist__NotifyMovedTree(next);
        CProtagonist* child = self->groupNode->links.child;
        if (child) CProtagonist__NotifyMovedTree(child);
    }
}

void CProtagonist::Actor_v20()
{
    CActor::Actor_v20();
    CProtagonist__NotifyAttached(this);
}

// Attaches it to a parent, or detaches it with 0. Returns 0 when that will be done at the start of the next step, 1 if the
// parent is the same, 2 if this actor is in no group and 3 if the parent is in none.
extern "C" int CProtagonist__AttachTo(CProtagonist* self, CProtagonist* parent)
{
    ProtagonistNode* node = self->groupNode;
    int result;
    if (node) result = Attachment__SetParent(node, (int)parent);
    else result = 2;
    return result;
}

// The actor it stands on, or 0.
extern "C" CProtagonist* CProtagonist__GetParent(CProtagonist* self)
{
    ProtagonistNode* node = self->groupNode;
    if (!node) return 0;
    return node->links.parent;
}

static inline int IsAlone(const ProtagonistNode* node)
{
    int alone = 0;
    if (!node->links.parent) alone = node->links.child == 0;
    return alone;
}
// It stands on nothing and nothing stands on it.
extern "C" int CProtagonist__IsUnattached(CProtagonist* self)
{
    ProtagonistNode* node = self->groupNode;
    return !node || IsAlone(node);
}

// The shapes near an actor, for its bone chains.
template <int N> struct ColliderBuffer : Colliders {
    GP(CollisionShape) buffer[N];

    ColliderBuffer()
    {
        count = 0;
        capacity = N;
        items = buffer;
    }
    void Collect(PooledListChunk* found)
    {
        if (!found) return;
        for (Contact* c = found->items; c; c = c->next)
            for (Touch* t = c->touches; t; t = t->next) {
                if (count >= capacity) return;
                items[count++] = t->b;
            }
    }
};

// Animation step: gives the bone chains the shapes near them, moves the bones, then the volumes that follow the bones.
void CProtagonist::Protagonist_v24(int force)
{
    Vec3f lo, hi;
    Profiler__Start(0x1B);
    ColliderBuffer<50> colliders;
    if (CActor__GetChainBounds(this, &lo, &hi)) {
        gCollision->pool.Rewind();
        CQueryAabb query;
        query.box.Set(lo, hi);
        query.excludeMask = kLayer80000000.Plus(chainLayers);
        query.Ignore(this);
        colliders.Collect(gCollision->Find(&query));
    }
    SetChainColliders(this, &colliders);
    Profiler__Stop(0x1B);
    CActor::Actor_v13(force, 0);
    if (Protagonist_v36()) CProtagonist__UpdateVolumes(this);
}

// Makes room for volumes on bones. They replace the ones that are there.
extern "C" void CProtagonist__CreateVolumes(CProtagonist* self, int capacity)
{
    if (self->volumes) CollisionVolumeSet__Destroy(self->volumes, 3);
    if (self->volumeBones) MemFree(self->volumeBones);
    if (self->volumeCenters) MemFree(self->volumeCenters);
    self->volumes = (CollisionVolumeSet*)CollisionVolumeSet__ctor(operator new(sizeof(CollisionVolumeSet)), (int)&self->box, capacity);
    self->volumeBones = (GP(void)*)MemAlloc(capacity * sizeof(GP(void)), 8);
    self->volumeCenters = (Vec3f*)MemAlloc(capacity * sizeof(Vec3f), 8);
    self->numVolumes = 0;
    self->useVolumes = 0;
}

// Adds a volume with the bounds of the named bone; 0 if there is no such bone or no room.
extern "C" int CProtagonist__AddBoneVolumeByName(CProtagonist* self, const char* bone)
{
    U8 index;
    int added;
    if (GetBoneIndex(self, bone, &index)) added = CProtagonist__AddBoneVolume(self, (Bone*)CActor__GetBoneById(self, index), 0);
    else added = 0;
    return added;
}

// Aabb that is copied corner by corner.
struct VolumeBox : Aabb {
    VolumeBox() {}
    VolumeBox(const VolumeBox& o) { lo = o.lo; hi = o.hi; }
    VolumeBox& operator=(const VolumeBox& o) { lo = o.lo; hi = o.hi; return *this; }
};
static inline VolumeBox Bounds(const BoneDef* def) { return *(const VolumeBox*)&def->box; }
// ObbShape without its frame.
struct UnusedBox : CollisionShape {
    Aabb box;
    F32 radius;
};
static inline void SetBox(ObbShape& shape, const Aabb& box)
{
    shape.box.Set(box.lo, box.hi);
    shape.radius = shape.box.hi.Length();
    // No code, but the function needs its place on the stack.
    UnusedBox unused;
}
// Puts the volume in the frame of a bone, around the point center of that frame.
static inline void SetFrame(CollisionVolume& volume, const Mtx44& m, const Vec3f& center)
{
    volume.box.ownRot.Set(m);
    volume.box.ownPos = m.Pos();
    volume.box.ownPos += center * volume.box.ownRot;
}

// Adds a volume that follows the bone. Its size and place come from bounds, or from the box of the bone if that is 0.
extern "C" int CProtagonist__AddBoneVolume(CProtagonist* self, Bone* bone, const Aabb* bounds)
{
    if (!self->volumes || self->numVolumes >= (U32)self->volumes->count) return 0;
    VolumeBox box;
    if (bounds) box = *(const VolumeBox*)bounds;
    else box = Bounds(bone->def);
    Vec3f center = (box.lo + box.hi) * 0.5f;
    box.hi -= center;
    box.lo = -box.hi;
    CollisionVolume& volume = self->volumes->volumes[self->numVolumes];
    SetBox(volume.box, box);
    Mtx44 m;
    m.Mul(bone->def->bind, bone->world);
    m.Mul(m, self->ts->mtx);
    SetFrame(volume, m, center);
    self->volumeBones[self->numVolumes] = bone;
    self->volumeCenters[self->numVolumes] = center;
    self->numVolumes++;
    return 1;
}

// Ends the adding of volumes: room that was not used is given up.
extern "C" void CProtagonist__EndVolumes(CProtagonist* self)
{
    CollisionVolumeSet* volumes = self->volumes;
    U32 n = self->numVolumes;
    if (n < (U32)volumes->count) volumes->count = n;
}

// Scales the volume of a bone; 0 if the bone has none.
extern "C" int CProtagonist__ScaleBoneVolume(CProtagonist* self, const char* boneName, const Vec3f* scale)
{
    if (!self->volumes) return 0;
    U8 index;
    if (!GetBoneIndex(self, boneName, &index)) return 0;
    void* bone = CActor__GetBoneById(self, index);
    unsigned i;
    for (i = 0; i < (U32)self->volumes->count; i++)
        if (bone == self->volumeBones[i]) break;
    if (i == (U32)self->volumes->count) return 0;
    ObbShape* shape = &self->volumes->volumes[i].box;
    Aabb& box = shape->box;
    box.lo = box.lo * Mat33(*scale);
    box.hi = box.hi * Mat33(*scale);
    return 1;
}

// Moves the volume of a bone in the frame of the bone; 0 if the bone has none.
extern "C" int CProtagonist__MoveBoneVolume(CProtagonist* self, const char* boneName, const Vec3f* offset)
{
    if (!self->volumes) return 0;
    U8 index;
    if (!GetBoneIndex(self, boneName, &index)) return 0;
    void* bone = CActor__GetBoneById(self, index);
    unsigned i;
    for (i = 0; i < (U32)self->volumes->count; i++)
        if (bone == self->volumeBones[i]) break;
    if (i == (U32)self->volumes->count) return 0;
    self->volumeCenters[i] += *offset;
    return 1;
}

static inline CollisionVolume& VolumeAt(CollisionVolumeSet* set, unsigned i) { return set->volumes[i]; }
// Moves all volumes to their bones.
extern "C" void CProtagonist__UpdateVolumes(CProtagonist* self)
{
    if (!self->volumes) return;
    for (unsigned i = 0; i < (U32)self->volumes->count; i++) {
        Mtx44 m;
        m.Mul(((Bone*)self->volumeBones[i])->def->bind, ((Bone*)self->volumeBones[i])->world);
        m.Mul(m, self->ts->mtx);
        SetFrame(VolumeAt(self->volumes, i), m, self->volumeCenters[i]);
    }
}

// The bone that volume i follows.
extern "C" Bone* CProtagonist__GetVolumeBone(CProtagonist* self, int i) { return (Bone*)self->volumeBones[i]; }

// The centre of volume i in the frame of its bone.
extern "C" Vec3f* CProtagonist__GetVolumeCenter(CProtagonist* self, int i) { return &self->volumeCenters[i]; }

// Lets it collide again.
extern "C" void CProtagonist__EnableCollision(CProtagonist* self)
{
    if (self->nonProtagonist) {
        EnterProtagonists(gActorMgr, self);
        self->nonProtagonist = 0;
    }
}

// From now on it moves without collision.
extern "C" void CProtagonist__DisableCollision(CProtagonist* self)
{
    if (self->nonProtagonist != 1) {
        LeaveProtagonists(gActorMgr, self);
        self->nonProtagonist = 1;
    }
}

// Size of what CProtagonist itself adds to the save record: nothing.
extern "C" int CProtagonist__OwnSaveSize(CProtagonist*) { return 0; }

int CProtagonist::Actor_v22() { return CProtagonist__OwnSaveSize(this) + CActor::Actor_v22(); }

int CProtagonist::Actor_v23(void* record, int save)
{
    char* base = (char*)record;
    base += CProtagonist__OwnSaveSize(this);
    CActor::Actor_v23(base, save);
    return CProtagonist::Actor_v22();
}

// Bounds of the turned box in the world.
static inline int GetBounds(const ObbShape& box, StageVolume* out)
{
    out->kind = 2;
    Vec3f e;
    e.x = X(box.box.hi) * fabsf(box.rot->m[0]) + Y(box.box.hi) * fabsf(box.rot->m[3]) + Z(box.box.hi) * fabsf(box.rot->m[6]);
    e.y = X(box.box.hi) * fabsf(box.rot->m[1]) + Y(box.box.hi) * fabsf(box.rot->m[4]) + Z(box.box.hi) * fabsf(box.rot->m[7]);
    e.z = X(box.box.hi) * fabsf(box.rot->m[2]) + Y(box.box.hi) * fabsf(box.rot->m[5]) + Z(box.box.hi) * fabsf(box.rot->m[8]);
    const Vec3f& center = *box.pos;
    out->lo = center - e.Ref();
    out->hi = center + e.Ref();
    return 1;
}
int CProtagonist::StageEntity_v00(StageVolume* out) { return GetBounds(box, out); }

const char* CProtagonist::GetTypeName() { return "Protagonist"; }

// Whether the actor is in the list of the protagonists; the pointer may be stale.
extern "C" int Cast__IsProtagonist(CActor* actor)
{
    // The loop only comes out right when n holds the manager first.
    ActorListNode* n = (ActorListNode*)(void*)gActorMgr;
    CActorMgr* mgr = (CActorMgr*)(void*)n;
    for (n = ((CActorMgr*)(void*)n)->protagonists.head; n; n = mgr->protagonists.Next(n))
        if (actor == n->actor) return 1;
    return 0;
}
