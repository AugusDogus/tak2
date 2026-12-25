// Small functions of the physics classes: forces of the bone chains, the default virtuals of CProtagonist, the node pools
// of ProtagonistGroup and CActorMgr, the surfaces of the level geometry, and the tuning table of the bone chains.
#define OWNS_80259768
#include "port/types.h"
#include "math/vec.h"
#include "game/functions.h"
#include "game/actor.h"
#include "game/actor_mgr.h"
#include "game/chain.h"
#include "game/heap.h"
#include "game/offset.h"
#include "game/rigid_body.h"
#include "game/variables.h"
#include "game/world.h"

extern "C" {
int sprintf(char*, const char*, ...);
extern const S32 lbl_80407084;                      // 0: the contact is ignored
extern char lbl_80373600[];                         // vtable of ActorInterface
void DynamicBoneChain__ClearForces(DynamicBoneChain* self);
void DynamicBoneChain__CollideAllWithBoxes(DynamicBoneChain* self, Colliders* colliders);

// Each entry has a default and a range; the last argument is the event sent on a change, -1 for none.
void BindInt(TuningTable* table, S32* value, const char* name, int initial, int min, int max, int event) asm("DataVarInt");
void BindBool(TuningTable* table, S32* value, const char* name, int initial, int event) asm("DataVarBool");
void BindFloat(TuningTable* table, F32* value, const char* name, float initial, float min, float max, int event)
    asm("CTuningSet__BindFloat");
void BindString(TuningTable* table, char* value, const char* name, const char* initial, int size, int event)
    asm("TuningTable__AddString");
void BindVector(TuningTable* table, Vec3f* value, const char* name, float x, float y, float z, float minX, float minY, float minZ,
                float maxX, float maxY, float maxZ, int event) asm("TuningTable__AddVector");
// The file has the mass, the value is 1 / mass.
void BindMass(TuningTable* table, F32* invMass, const char* name, float initial, float min, float max, int event)
    asm("DynamicBoneChainParams__RegisterRealVariable");
void TuningTable_dtor(TuningTable* self, int flags) asm("TuningTable__Destroy");
}

inline void* operator new(unsigned, void* p) throw() { return p; }

// ---- DynamicBoneChain ----

// Clears the forces on the nodes of a chain and of the chains below it.
extern "C" void DynamicBoneChain__ClearForces(DynamicBoneChain* self)
{
    for (int i = 0; i < self->count; i++) ZeroVec(self->nodes[i].force);
    if (self->nextChain) DynamicBoneChain__ClearForces(self->nextChain);
}

// Moves a chain and the chains below it out of the boxes, without a pass over the link lengths.
extern "C" void DynamicBoneChain__CollideAllWithBoxes(DynamicBoneChain* self, Colliders* colliders)
{
    DynamicBoneChain__SatisfyConstraints(self, colliders, 0);
    if (self->nextChain) DynamicBoneChain__CollideAllWithBoxes(self->nextChain, colliders);
}

// ---- CProtagonist: what an actor does that does not override it ----

void CProtagonist::Protagonist_v25(F32 dt) {}
void CProtagonist::Protagonist_v26(F32 dt) {}
void CProtagonist::Protagonist_v27(F32 dt) {}
void CProtagonist::Protagonist_v28() {}
int CProtagonist::Protagonist_v29(CActor* other) { return pushHint; }
int CProtagonist::Protagonist_v30(CActor* other, Contact* contact, U32* mine, U32* theirs) { return 0; }
int CProtagonist::Protagonist_v31(CActor* other, Contact* contact, int arg) { return lbl_80407084; }
int CProtagonist::Protagonist_v32(CActor* other, Contact* contact) { return 0; }
void CProtagonist::Protagonist_v33(CActor* other, Contact* contact) {}
int CProtagonist::Protagonist_v34() { return 0; }
int CProtagonist::Protagonist_v35(CActor* by, Weapon* weapon, Vec3f* point, Vec3f* normal, F32 a, F32 b, char* xf, S32* result,
                                  int surface)
{
    return 0;
}
CollisionVolumeSet* CProtagonist::Protagonist_v36() { return useVolumes ? volumes : 0; }
void CProtagonist::Protagonist_v37(int use) { useVolumes = use; }
void CProtagonist::Protagonist_v38() {}
void CProtagonist::Protagonist_v39() {}
void CProtagonist::Protagonist_v40(void* node) {}
Vec3f* CProtagonist::Protagonist_v41() { return &vel; }
void CProtagonist::Protagonist_v43(int arg) {}
void CProtagonist::Protagonist_v44() {}

static inline void SetReach(F32* reach, float minX, float minZ, float maxX, float maxZ)
{
    reach[0] = minX;
    reach[1] = minZ;
    reach[2] = maxX;
    reach[3] = maxZ;
}

// Rectangle on the ground (x and z) that the box can reach in dt seconds at the present velocity.
void CProtagonist::Protagonist_v42(F32 dt)
{
    ObbShape* shape = &box;
    float r = shape->radius;
    float x0 = shape->pos->x - r, z0 = shape->pos->z - r, x1 = shape->pos->x + r, z1 = shape->pos->z + r;
    Vec3f* v = Protagonist_v41();
    if (v->x < 0.0f) x0 += v->x * dt;
    else x1 += v->x * dt;
    if (v->z < 0.0f) z0 += v->z * dt;
    else z1 += v->z * dt;
    SetReach(unk_174, x0, z0, x1, z1);
}

// ---- ProtagonistGroup ----

// First subgroup of a list.
extern "C" ProtagonistSubgroup* ProtagonistSubgroupList__First(List<ProtagonistSubgroup>* list) { return list->head; }

// True if a list of subgroups is empty.
extern "C" int ProtagonistSubgroupList__IsEmpty(List<ProtagonistSubgroup>* list) { return list->head == 0; }

ProtagonistList::~ProtagonistList() {}

// ActorListOwner_v00: creates a node from the pool.
extern "C" ActorListNode* ProtagonistGroup__CreateNode(ProtagonistGroup* self, CActor* actor, ActorList* list)
{
    return new (self->nodes.Alloc()) ProtagonistNode(actor, list);
}

// Destroys a node and gives it back to the pool.
void ProtagonistGroup::ActorListOwner_v01(ActorListNode* node) { nodes.Free((ProtagonistNode*)node); }

// ---- SurfaceMap: the level geometry does not move, so its local space is the world ----

// Destructor.
extern "C" void SurfaceMap__Destroy(SurfaceMap* self, int flags)
{
    OFF(void*, self, 0) = lbl_80373600;
    if (flags & 1) operator delete(self);
}

Vec3f SurfaceMap::ActorInterface_v06(const Vec3f& point) { return point; }
Vec3f SurfaceMap::ActorInterface_v07(const Vec3f& point) { return point; }
Vec3f SurfaceMap::ActorInterface_v08(const Vec3f& point)
{
    Vec3f v;
    ZeroVec(v);
    return v;
}
Vec3f SurfaceMap::ActorInterface_v09(const Vec3f& dir) { return dir; }
Vec3f SurfaceMap::ActorInterface_v10(const Vec3f& dir) { return dir; }
int SurfaceMap::ActorInterface_v12() { return unk_08; }
void SurfaceMap::ActorInterface_v13(int value) { currentPart = value; }

// Surface type of a part of the geometry; a part below 0 stands for currentPart.
int SurfaceMap::ActorInterface_v11(const Vec3f& point, const Vec3f& dir, int part)
{
    if (part < 0) {
        part = currentPart;
        if (part < 0) return defaultSurface;
    }
    // With `full` the table holds the parts from first to last; without it the range wraps around.
    if (full ? (part < first || part > last) : (part < first && part > last)) return defaultSurface;
    return table[part & 63];
}

// ---- CActorMgr ----

// ActorListOwner_v00: creates a node from the pool.
extern "C" ActorListNode* CActorMgr__CreateNode(CActorMgr* self, CActor* actor, ActorList* list)
{
    return new (self->nodePool.Alloc()) ActorListNode(actor, list);
}

// ActorListOwner_v01: destroys a node and gives it back to the pool.
extern "C" void CActorMgr__FreeNode(CActorMgr* self, ActorListNode* node) { self->nodePool.Free(node); }

// ---- DynamicBoneChainParams ----

// Destructor.
extern "C" void DynamicBoneChainParams__Destroy(DynamicBoneChainParams* self, int flags)
{
    delete[] self->values.nodes;
    TuningTable_dtor(self, flags);
}

// The entries that belong to the whole chain. A macro, because the values are members of two classes.
#define BIND_CHAIN(o)                                                                                                        \
    BindFloat(this, &(o)->iterationRate, "IterationRate", 300.0f, 0.0f, 3000.0f, -1);                                        \
    BindFloat(this, &(o)->globalDamping, "GlobalDamping", 0.97f, 0.0f, 1.0f, -1);                                            \
    BindVector(this, &(o)->gravity, "Gravity", 0.0f, -9.81f, 0.0f, -50.0f, -50.0f, -50.0f, 50.0f, 50.0f, 50.0f, -1);         \
    BindBool(this, &(o)->interactiveBox, "InteractiveBox", 0, -1);                                                           \
    BindString(this, (o)->boxParent, "BoxParent", "", 16, -1);                                                               \
    BindVector(this, &(o)->boxLocation, "BoxLocation", 0.0f, 0.0f, 0.0f, -0.5f, -0.5f, -0.5f, 0.5f, 0.5f, 0.5f, -1);         \
    BindVector(this, &(o)->boxOrientation, "BoxOrientation", 0.0f, 0.0f, 0.0f, -1.58f, -1.58f, -1.58f, 1.58f, 1.58f, 1.58f, -1); \
    BindVector(this, &(o)->boxSize, "BoxSize", 1.0f, 1.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.5f, 0.5f, 0.5f, -1);                    \
    BindFloat(this, &(o)->constraintScale, "ConstraintScale", 1.0f, 0.0f, 2.0f, -1)

// Binds the values of a chain, or without one those of the table itself, which then has no nodes.
void DynamicBoneChainParams::Register()
{
    delete[] values.nodes;
    DynamicBoneChain* chain = values.chain;
    if (chain) {
        char name[100];
        for (int i = 0; i < chain->count; i++) {
            sprintf(name, "ControlMask%d", i);
            if (chain->nodes[i].controlMask == 0) BindInt(this, &chain->nodes[i].controlMask, name, kChainGravity, 0, 31, -1);
            else BindInt(this, &chain->nodes[i].controlMask, name, chain->nodes[i].controlMask, 0, 31, -1);
            sprintf(name, "Mass%d", i);
            BindMass(this, &chain->nodes[i].invMass, name, 1.0f, 0.0f, 100.0f, -1);
            sprintf(name, "NaturalFrequency%d", i);
            BindFloat(this, &chain->nodes[i].naturalFrequency, name, 6.0f, 0.0f, 50.0f, -1);
            sprintf(name, "DampingFactor%d", i);
            BindFloat(this, &chain->nodes[i].dampingFactor, name, 1.0f, 0.0f, 3.0f, -1);
            sprintf(name, "DragCoefficient%d", i);
            BindFloat(this, &chain->nodes[i].dragCoefficient, name, 0.0f, 0.0f, 5.0f, -1);
        }
        BIND_CHAIN(chain);
    } else {
        values.count = 0;
        values.nodes = 0;
        BIND_CHAIN(&values);
    }
}

void DynamicBoneChainParams::HandleEvent(int id, void* data, CActor* sender) {}
int DynamicBoneChainParams::GetDataSize() { return sizeof(ChainVars); }

// ---- Start of the program ----

// Constructs the global objects of the physics code.
extern "C" void fn_8025A954() { fn_802577F8(1, 0xFFFF); }
