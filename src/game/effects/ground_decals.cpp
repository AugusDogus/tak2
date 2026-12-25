// Ground decals: models such as footprints that lie on the ground and fade out, their sets, and the manager of the sets.
#define OWNS_802EAA4C
#include "game/functions.h"
#include "game/camera.h"
#include "game/effect.h"
#include "game/engine.h"
#include "game/files.h"
#include "game/lodbounds.h"
#include "game/pool.h"
#include "game/query.h"

// GroundDecalSet::flags
enum { kDecalsExpire = 1 };

inline void* operator new(unsigned, void* place) { return place; }

extern "C" {
void GroundDecalSet__Destroy(GroundDecalSet* self, int flags);
int GroundDecalSet__AddDecal(GroundDecalSet* self, const Vec3f* pos, const Vec3f* right, const Vec3f* up, const Vec3f* forward);
void GroundDecalSet__ReleaseDecal(GroundDecalSet* self, GroundDecal* decal);
float GroundDecalSet__FindGround(GroundDecalSet* self, const Vec3f* pos, Vec3f* normal);
ModelRef* GroundDecalMgr__GetModel(GroundDecalMgr* self, int index);

ModelRef* LoadModel(LoadContext* files, const char* name, int, int) asm("LoadContext__LoadModel");
GroundDecalSet* ConstructSet(void* place, GroundDecalMgr* mgr) asm("GroundDecalSet__Construct");
}

// GroundDecalSet does not declare its destructor, so the function of its list that deletes sets is given here.
template <> inline void List<GroundDecalSet>::Delete(GroundDecalSet* set)
{
    if (head == set) head = set->next;
    else set->prev->next = set->next;
    if (tail == set) tail = set->prev;
    else set->next->prev = set->prev;
    if (owns) {
        if (set) GroundDecalSet__Destroy(set, 3);
    } else {
        set->prev = 0;
        set->next = 0;
    }
    count--;
}

extern "C" void GroundDecalSet__Destroy(GroundDecalSet* self, int flags)
{
    GroundDecal* next = self->decals.head;
    while (next) {
        GroundDecal* decal = next;
        next = next->next;
        GroundDecalSet__ReleaseDecal(self, decal);
    }
    self->decals.pool.~NodePool<GroundDecal>();
    self->decals.List<GroundDecal>::~List<GroundDecal>();
    if (flags & 1) delete (char*)self;
}

// Puts a decal on the ground at pos, turned to the heading `angle` in degrees.
extern "C" void GroundDecalSet__AddOnGround(GroundDecalSet* self, const Vec3f* pos, float angle)
{
    angle += Random__FloatSigned() * self->angleVar;
    Vec3f normal;
    float x = pos->x;
    Vec3f place(x, GroundDecalSet__FindGround(self, pos, &normal) + self->groundOffset, pos->z);
    angle *= lbl_80406F88;
    Vec3f heading(sinf(angle), 0.0f, cosf(angle));
    Vec3f right(Cross(normal, heading));
    Vec3f forward(Cross(right, normal));
    GroundDecalSet__AddDecal(self, &place, &right, &normal, &forward);
}

// Fades out the oldest decals above maxDecals, and those that have expired. The camera is not used.
extern "C" void GroundDecalSet__Update(GroundDecalSet* self, CCameraMgr* camera)
{
    GroundDecal* decal = self->decals.head;
    int extra = self->count - self->maxDecals;
    if (decal && self->count > self->maxDecals) {
        for (int i = 0; i < extra; i++) {
            decal->Fade(gTime.dt);
            if (decal->alpha == 0.0f) {
                GroundDecal* done = decal;
                decal = decal->next;
                GroundDecalSet__ReleaseDecal(self, done);
                self->count--;
            } else
                decal = decal->next;
        }
    }
    if (self->flags & kDecalsExpire) {
        decal = self->decals.head;
        while (decal) {
            float age = gTime.time - decal->startTime;
            if (age > self->holdTime && age < self->holdTime + self->fadeTime)
                decal->alpha = self->alpha * (1.0f - (age - self->holdTime) / self->fadeTime);
            if (!(age < self->holdTime + self->fadeTime)) {
                GroundDecal* done = decal;
                decal = decal->next;
                GroundDecalSet__ReleaseDecal(self, done);
                self->count--;
            } else
                decal = decal->next;
        }
    }
}

static inline GroundDecal* NewDecal(NodePool<GroundDecal>& pool)
{
    void* place = pool.Alloc();
    if (!place) return 0;
    return new (place) GroundDecal;
}
// Mtx44::PostScale gives other code: it takes the ones as arguments.
static inline void SetScaleX(Mtx44& m, float x)
{
    m.m[0][0] = x; m.m[0][1] = 0.0f; m.m[0][2] = 0.0f; m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f; m.m[1][1] = 1.0f; m.m[1][2] = 0.0f; m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f; m.m[2][1] = 0.0f; m.m[2][2] = 1.0f; m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f; m.m[3][1] = 0.0f; m.m[3][2] = 0.0f; m.m[3][3] = 1.0f;
}
static inline void SetScaleZ(Mtx44& m, float z)
{
    m.m[0][0] = 1.0f; m.m[0][1] = 0.0f; m.m[0][2] = 0.0f; m.m[0][3] = 0.0f;
    m.m[1][0] = 0.0f; m.m[1][1] = 1.0f; m.m[1][2] = 0.0f; m.m[1][3] = 0.0f;
    m.m[2][0] = 0.0f; m.m[2][1] = 0.0f; m.m[2][2] = z; m.m[2][3] = 0.0f;
    m.m[3][0] = 0.0f; m.m[3][1] = 0.0f; m.m[3][2] = 0.0f; m.m[3][3] = 1.0f;
}
static inline void ScaleX(Mtx44& m, float x) { Mtx44 s; SetScaleX(s, x); m.Mul(m, s); }
static inline void ScaleZ(Mtx44& m, float z) { Mtx44 s; SetScaleZ(s, z); m.Mul(m, s); }

// Adds a decal with the given place and axes to the scene. 0 if the model or the memory is missing.
extern "C" int GroundDecalSet__AddDecal(GroundDecalSet* self, const Vec3f* pos, const Vec3f* right, const Vec3f* up, const Vec3f* forward)
{
    ModelRef* model = GroundDecalMgr__GetModel(self->mgr, self->model);
    if (!model) return 0;
    GroundDecal* decal = NewDecal(self->decals.pool);
    if (!decal) return 0;
    Instance__InitFromModel(model, decal, &decal->ownInfo, 1);
    decal->mtx.SetIdentity();
    decal->mtx.SetRight(*right);
    decal->mtx.SetUp(*up);
    decal->mtx.SetFwd(*forward);
    if (self->scaleX != 1.0f) ScaleX(decal->mtx, self->scaleX);
    if (self->scaleZ != 1.0f) ScaleZ(decal->mtx, self->scaleZ);
    decal->mtx.SetPos(*pos);
    decal->UpdateBounds();
    decal->flags |= 0x1480;
    decal->state |= 0x80 | kInstanceNoZWrite;
    decal->startTime = gTime.time;
    decal->alpha = self->alpha;
    SceneMgr__AttachInstance(decal, 0, 0);
    self->decals.AddTail(decal);
    self->count++;
    return 1;
}

// Takes a decal out of the scene and gives it back to the pool. The caller counts.
extern "C" void GroundDecalSet__ReleaseDecal(GroundDecalSet* self, GroundDecal* decal)
{
    if (decal) {
        SceneMgr__DetachInstance(decal, 0);
        Instance__Release(decal);
        self->decals.Remove(decal);
        self->decals.pool.Free(decal);
    }
}

// Height and normal of the ground under pos, searched from rayHeight above it. Without ground the height of pos and up.
extern "C" float GroundDecalSet__FindGround(GroundDecalSet* self, const Vec3f* pos, Vec3f* normal)
{
    gCollision->pool.Rewind();
    CQueryXZ query;
    query.includeMask = kLayerC0000000;
    query.Above(*pos, self->rayHeight);
    const RayShape* ray = &query.ray;
    if (!gCollision->Find(&query)) {
        normal->Set(0.0f, 1.0f, 0.0f);
        return pos->y;
    }
    GetHitNormal(*ray, *normal);
    CQueryXZ& found = query;    // only for the register that holds the address of the query
    return query.end.y;
}

extern "C" GroundDecalMgr* GroundDecalMgr__Construct(GroundDecalMgr* self)
{
    new (&self->models) Array<ModelRef>(4, 4, 1);
    new (&self->sets) List<GroundDecalSet>(0);
    return self;
}

extern "C" void GroundDecalMgr__Destroy(GroundDecalMgr* self, int flags)
{
    self->sets.~List<GroundDecalSet>();
    self->models.~Array<ModelRef>();
    if (flags & 1) delete (char*)self;
}

// Called after the construction; there is nothing left to set up.
extern "C" int GroundDecalMgr__Init(GroundDecalMgr* self) { return 1; }

// Deletes all sets and unloads the models.
extern "C" void GroundDecalMgr__Clear(GroundDecalMgr* self)
{
    GroundDecalSet* next = self->sets.head;
    while (next) {
        GroundDecalSet* set = next;
        next = next->next;
        self->sets.Remove(set);
        if (set) GroundDecalSet__Destroy(set, 3);
    }
    for (int i = 0; i < self->models.count; i++) LoadContext__UnloadObject((char*)&gDataPath, &self->models[i]);
    self->models.Clear();
}

extern "C" void GroundDecalMgr__Update(GroundDecalMgr* self, CCameraMgr* camera)
{
    for (GroundDecalSet* set = self->sets.head; set; set = set->next) GroundDecalSet__Update(set, camera);
}

// A ModelRef that is assigned member by member.
struct ModelEntry : ModelRef {
    void Set(Model* m, LodSet* l) { model = m; lods = l; }
    ModelEntry& operator=(const ModelEntry& o) { Set(o.model, o.lods); return *this; }
};

// Returns the index for GroundDecalSet::model. A model that is not found gives 0, which is also the index of the first one.
extern "C" int GroundDecalMgr__LoadDecalModel(GroundDecalMgr* self, LoadContext* files, const char* name)
{
    ModelEntry* file = (ModelEntry*)LoadModel(files, name, 0, 0);
    if (!file) return 0;
    ModelEntry model = *file;
    Array<ModelEntry>& models = (Array<ModelEntry>&)self->models;
    models.Add(model);
    return models.count - 1;
}

extern "C" GroundDecalSet* GroundDecalMgr__CreateSet(GroundDecalMgr* self, int model, int flags)
{
    GroundDecalSet* set = ConstructSet(::operator new(sizeof(GroundDecalSet)), self);
    if (!set) return 0;
    self->sets.AddTail(set);
    set->model = model;
    set->flags = flags;
    return set;
}

// The model with this index, 0 if there is none.
extern "C" ModelRef* GroundDecalMgr__GetModel(GroundDecalMgr* self, int index)
{
    if (index < 0 || index >= self->models.count) return 0;
    return self->models.Slot(index);
}
