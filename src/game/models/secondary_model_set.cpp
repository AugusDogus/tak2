// The secondary models (cloth) of an actor: SecondaryModelSet, an array of instances that each draw a SecondaryModel.
#define OWNS_80278A80
#include "game/functions.h"
#include "game/actor.h"
#include "game/chain.h"
#include "game/model.h"

// The manager of the scenes, up to the member that is used here.
struct SceneMgr {
    char unk_00[0x8C];
    S32 frame;                          // 0x8C, number of the current frame
};

extern "C" {
extern SceneMgr lbl_803D6A08;

SecondaryModel* SecondaryModel__Construct(SecondaryModel* self, ClothDef* def, Instance* owner, MeshLOD* lod, const char* section);
void SecondaryModel__Reset(SecondaryModel* self);
int SecondaryModel__Update(SecondaryModel* self, float dt, int byDistance);
void SecondaryModel__GetBounds(SecondaryModel* self, Vec3f* lo, Vec3f* hi, int grow);
void SecondaryModel__SetColor(SecondaryModel* self, U32 color);
}

// Adds the offset to the address as numbers: `instances + i` gives another order of the operands.
static inline Instance* At(const SecondaryModelSet* set, int i) { return (Instance*)(i * sizeof(Instance) + (int)set->instances); }
static inline SecondaryModel* ModelOf(const SecondaryModelSet* set, int i) { return (SecondaryModel*)set->instances[i].effect; }

extern "C" {

// The constructor: room for `capacity` models that follow the instance `owner`.
SecondaryModelSet* SecondaryModelSet__Construct(SecondaryModelSet* set, int capacity, Instance* owner)
{
    set->owner = owner;
    set->capacity = capacity;
    if (capacity <= 0) {
        set->instances = 0;
    } else {
        set->instances = new Instance[capacity];
    }
    set->count = 0;
    set->simulated = 0;
    return set;
}

void SecondaryModelSet__Destroy(SecondaryModelSet* set, int flags)
{
    for (int i = 0; i < set->count; i++) {
        SceneMgr__DetachInstance(&set->instances[i], 0);
        RenderInstance__FreeInstanceData(At(set, i));
        RenderInstance__ReleaseRuntimeData(At(set, i));
        Heap_Delete(set->instances[i].info);
        delete set->instances[i].effect;
    }
    if (set->instances) Heap_DeleteArray(set->instances);
    if (flags & 1) Heap_Delete(set);
}

// Adds a model for the actor and puts it into the scenes. Returns 0 if the set is full or the instance cannot be made.
int SecondaryModelSet__AddModel(SecondaryModelSet* set, ClothDef* def, CActor* actor)
{
    if (set->count >= set->capacity) return 0;
    SecondaryModel* model = SecondaryModel__Construct((SecondaryModel*)operator new(sizeof(SecondaryModel)), def, set->owner, 0, 0);
    InstanceInfo* info = new InstanceInfo;
    if (!Instance__InitFromEffect(model, &set->instances[set->count], info, 1)) {
        delete info;
        delete model;
        return 0;
    }
    info->actor = actor;
    SceneMgr__AttachInstance(&set->instances[set->count], 0, 0);
    set->count++;
    return 1;
}

void SecondaryModelSet__SetVisibilitySetByName(SecondaryModelSet* set, const char* name)
{
    for (int i = 0; i < set->count; i++) SceneMgr__AttachInstance(&set->instances[i], 0, (int)name);
}

void SecondaryModelSet__SetVisibilitySetByIndex(SecondaryModelSet* set, int index)
{
    for (int i = 0; i < set->count; i++) SceneMgr__AttachInstanceToPartition(&set->instances[i], index, 0);
}

// All models show their rest pose in the next update.
void SecondaryModelSet__Reset(SecondaryModelSet* set)
{
    for (int i = 0; i < set->count; i++) SecondaryModel__Reset(ModelOf(set, i));
}

// Updates the models up to the first one that runs the full simulation: those after it stand still in this frame. The
// level of detail goes by the distance for a model that was drawn in this frame, else by whether a view sees it.
void SecondaryModelSet__Update(SecondaryModelSet* set, float dt)
{
    set->simulated = 0;
    for (int i = 0; i < set->count; i++) {
        set->simulated = set->simulated || SecondaryModel__Update(ModelOf(set, i), dt, set->instances[i].info->drawnFrame == lbl_803D6A08.frame);
        Instance* inst = At(set, i);
        inst->effect->UpdateBounds(inst);
    }
}

// The shapes that all models collide with.
void SecondaryModelSet__SetUpdateMode(SecondaryModelSet* set, Colliders* colliders)
{
    for (int i = 0; i < set->count; i++) ModelOf(set, i)->colliders = colliders;
}

// Grows a box by the bounds of the models, or sets it to them. The original takes the first model every time.
void SecondaryModelSet__GetBounds(SecondaryModelSet* set, Vec3f* lo, Vec3f* hi, int grow)
{
    SecondaryModel__GetBounds(ModelOf(set, 0), lo, hi, grow);
    for (int i = 0; i < set->count; i++) SecondaryModel__GetBounds(ModelOf(set, 0), lo, hi, 1);
}

// Gives all vertices of the models this colour.
void SecondaryModelSet__SetColor(SecondaryModelSet* set, U32 color)
{
    for (int i = 0; i < set->count; i++) SecondaryModel__SetColor(ModelOf(set, i), color);
}

}
