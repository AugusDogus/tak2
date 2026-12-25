// Manager of the water surfaces (gWater): the list of surfaces, what makes waves in them, the update and segment tests.
#define OWNS_802DC628
#include "game/functions.h"
#include "game/actor.h"
#include "game/engine.h"
#include "game/variables.h"
#include "game/water.h"

inline void* operator new(unsigned, void* p) { return p; }

enum { kProfileAnimatedHeightFields = 15 };

// Nearest hit of a segment with a water surface.
struct WaterHit {
    Vec3f pos;
    Vec3f normal;
    WaterMesh* mesh;
    F32 t;
};
SIZE_CHECK(WaterHit, 0x20);

extern "C" {
extern const S32 lbl_80407108;      // 0
extern const F32 kDegreesPerRadian asm("lbl_80406F8C");

int Water__AddSurface(CWaterMgr* self, WaterMesh* mesh);
WaterMesh* Water__FindPoolByNumber(CWaterMgr* self, int pool);
void Water__RemoveInteractingActor(CWaterMgr* self, CActor* actor);
void WaterSurface__SetDefaults(CWaterMgr* self, WaterSurfaceDef* def);
int WaterSurface__LoadSettings(CWaterMgr* self, const char* directory, char* name, WaterSurfaceDef* def);
WaterMesh* WaterSurface__Create(CWaterMgr* self, WaterSurfaceDef* def, int fromPool);
void WaterSurface__JoinPath(CWaterMgr* self, const char* directory, const char* name, char* out);
int MaterialLayer__ParseTevMode(CWaterMgr* self, const char* method);
}

static inline bool IsNegligible(float f) { return __builtin_fabsf(f) < 1e-7f; }

static inline void SinCos(float angle, float& s, float& c)
{
    s = sinf(angle);
    c = cosf(angle);
}
// Mtx44::SetRotY gives other stack slots in Water__AddPoolSurface.
static inline void SetRotY(Mtx44& rot, float angle)
{
    float s, c;
    SinCos(angle, s, c);
    rot.m[0][0] = c; rot.m[0][1] = 0.0f; rot.m[0][2] = -s; rot.m[0][3] = 0.0f;
    rot.m[1][0] = 0.0f; rot.m[1][1] = 1.0f; rot.m[1][2] = 0.0f; rot.m[1][3] = 0.0f;
    rot.m[2][0] = s; rot.m[2][1] = 0.0f; rot.m[2][2] = c; rot.m[2][3] = 0.0f;
    rot.m[3][0] = 0.0f; rot.m[3][1] = 0.0f; rot.m[3][2] = 0.0f; rot.m[3][3] = 1.0f;
}

extern "C" {
// Constructor. The lists do not own their nodes, the destructor deletes them.
CWaterMgr* Water__ctor(CWaterMgr* self)
{
    new (&self->surfaces) List<WaterMesh>(0);
    new (&self->actors) List<WaterActor>(0);
    new (&self->points) List<WaterPoint>(0);
    self->unk_34 = lbl_80407108;
    return self;
}

// Destructor.
void Water__dtor(CWaterMgr* self, int flags)
{
    WaterActor* actor = self->actors.head;
    while (actor) {
        WaterActor* next = actor->next;
        self->actors.Remove(actor);
        delete actor;
        actor = next;
    }
    WaterPoint* point = self->points.head;
    while (point) {
        WaterPoint* next = point->next;
        self->points.Remove(point);
        delete point;
        point = next;
    }
    WaterMesh* mesh = self->surfaces.head;
    while (mesh) {
        WaterMesh* removed = mesh;
        mesh = mesh->next;
        self->surfaces.Remove(removed);
        delete removed;
    }
    self->points.~List<WaterPoint>();
    self->actors.~List<WaterActor>();
    self->surfaces.~List<WaterMesh>();
    if (flags & 1) delete (void*)self;
}

int Water__AddSurface(CWaterMgr* self, WaterMesh* mesh)
{
    if (!mesh) return 0;
    self->surfaces.AddTail(mesh);
    return 1;
}

WaterMesh* Water__FindSurfaceByName(CWaterMgr* self, const char* name)
{
    for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next)
        if (strcasecmp(name, mesh->instanceInfo->name) == 0) return mesh;
    return 0;
}

// The surface that shows the ripples of a water pool.
WaterMesh* Water__FindPoolByNumber(CWaterMgr* self, int pool)
{
    for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next)
        if (pool == mesh->pool) return mesh;
    return 0;
}

// Makes a surface from its settings file; the name is also the name of the instance. 0 if it fails.
int Water__LoadSurface(CWaterMgr* self, const char* directory, char* name)
{
    WaterSurfaceDef def;
    WaterSurface__SetDefaults(self, &def);
    if (!WaterSurface__LoadSettings(self, directory, name, &def)) return 0;
    WaterMesh* mesh = WaterSurface__Create(self, &def, 0);
    if (!mesh) return 0;
    SceneMgr__AttachInstance(mesh->instance, 0, 0);
    strncpy(mesh->instanceInfo->name, name, 0x20);
    return Water__AddSurface(self, mesh);
}

// Makes a surface for one cell of a water pool, from the settings of the pool.
int Water__AddPoolSurface(CWaterMgr* self, WaterPoolDef* pool, const char* name, int cellX, int cellZ)
{
    WaterSurfaceDef def;
    WaterSurface__SetDefaults(self, &def);
    self->layerCount = 0;
    Vec3f offset((float)cellX * pool->cellSizeX, 0.0f, (float)cellZ * pool->cellSizeZ);
    Vec3f pos;
    Mtx44 rot;
    SetRotY(rot, pool->angle);
    offset = rot.Rotate(offset);
    pos = pool->position + offset;
    def.position.Set(pos.x, pos.y, pos.z);
    def.euler.Set(90.0f, pool->angle * kDegreesPerRadian, 0.0f);
    def.xGridSize = pool->cellSizeX;
    def.yGridSize = pool->cellSizeZ;
    if (def.xGridSize < 10.0f && def.yGridSize < 10.0f) def.yPoints = def.xPoints = 2;
    else if (def.xGridSize < 20.0f && def.yGridSize < 20.0f) def.yPoints = def.xPoints = 10;
    else if (def.xGridSize > 200.0f && def.yGridSize > 200.0f) def.yPoints = def.xPoints = 30;
    else def.yPoints = def.xPoints = 15;
    def.lockEdges = 1;
    def.wantVertexColors = 1;
    def.castShadows = 1;
    def.geometryAnimateLOD = 10.0f;
    def.textureAnimateLOD = 20.0f;
    def.waveSpeed = 0.5f;
    def.viscosity = 0.02f;
    def.isVisible = pool->isVisible;
    def.usePhysics = pool->usePhysics;
    self->layerCount = 0;
    int i;
    for (i = 0; i < 5; i++) {
        if (MaterialLayer__ParseTevMode(self, pool->layers[i].method) != -1) {
            def.layers[self->layerCount].textureIndex = pool->layers[i].textureIndex;
            strcpy(def.layers[self->layerCount].blend, pool->layers[i].blend);
            def.layers[self->layerCount].uWrap = pool->layers[i].uWrap;
            def.layers[self->layerCount].vWrap = pool->layers[i].vWrap;
            def.layers[self->layerCount].uFlow = pool->layers[i].uFlowRate;
            def.layers[self->layerCount].vFlow = pool->layers[i].vFlowRate;
            strcpy(def.layers[self->layerCount].method, pool->layers[i].method);
            strcpy(def.layers[self->layerCount].mapType, pool->layers[i].mapType);
            self->layerCount++;
        }
    }
    // The other layers are off: NONE is not a method.
    i = 0;
    int unusedTexture = strstr(pool->textureFile, "lava") == 0 ? 4 : 0;
    for (; i < 5 - self->layerCount; i++) {
        def.layers[self->layerCount + i].textureIndex = unusedTexture;
        strcpy(def.layers[self->layerCount + i].blend, "DEFAULT");
        def.layers[self->layerCount + i].uFlow = 0.0f;
        def.layers[self->layerCount + i].vFlow = 0.0f;
        def.layers[self->layerCount + i].uWrap = 1.0f;
        def.layers[self->layerCount + i].vWrap = 1.0f;
        strcpy(def.layers[self->layerCount + i].method, "NONE");
        strcpy(def.layers[self->layerCount + i].mapType, "DECAL");
    }
    def.wave.Freq = 0.5f;
    def.wave.Amp = 0.5f;
    strcpy(def.wave.Type, "NOISE");
    def.xSignal.Freq = 1.5f;
    def.xSignal.Amp = 0.2f;
    strcpy(def.xSignal.Type, "NOISE");
    def.ySignal.Freq = 1.5f;
    def.ySignal.Amp = 0.2f;
    strcpy(def.ySignal.Type, "NOISE");
    def.layers[0].uSignal.Freq = 1.0f;
    def.layers[0].uSignal.Amp = 0.02f;
    strcpy(def.layers[0].uSignal.Type, "NOISE");
    def.layers[0].vSignal.Freq = 0.5f;
    def.layers[0].vSignal.Amp = 0.4f;
    strcpy(def.layers[0].vSignal.Type, "NONE");
    strcpy(def.textureFile, pool->textureFile);
    def.layerCount = self->layerCount;
    WaterMesh* mesh = WaterSurface__Create(self, &def, 1);
    if (!mesh) return 0;
    mesh->layerCount = self->layerCount;
    SceneMgr__AttachInstance(mesh->instance, 0, 0);
    strncpy(mesh->instanceInfo->name, name, 0x20);
    return Water__AddSurface(self, mesh);
}

// Current level of the surface that shows a pool, -1 if there is none.
float Water__GetPoolLevel(CWaterMgr* self, int pool)
{
    WaterMesh* mesh = Water__FindPoolByNumber(self, pool);
    float level;
    if (!mesh) level = -1.0f;
    else level = mesh->level;
    return level;
}

// Makes the surfaces of a level: water0 to water15, as far as their settings files exist.
int Water__LoadLevelSurfaces(CWaterMgr* self, const char* directory)
{
    char name[0x100];
    char path[0x100];
    for (int i = 0; i < 16; i++) {
        sprintf(name, "water%d", i);
        WaterSurface__JoinPath(self, directory, name, path);
        if (CmdCon__VarFileExists(gConsole, path)) Water__LoadSurface(self, directory, name);
    }
    return 1;
}

// Lets an actor make waves: full power from maxSpeed on.
void Water__AddInteractingActor(CWaterMgr* self, CActor* actor, float maxSpeed, float power)
{
    if (!actor) return;
    Water__RemoveInteractingActor(self, actor);
    WaterActor* node = new WaterActor;
    if (!node) return;
    node->actor = actor;
    node->maxSpeed = maxSpeed;
    node->power = power;
    self->actors.AddTail(node);
}

void Water__RemoveInteractingActor(CWaterMgr* self, CActor* actor)
{
    if (!actor) return;
    for (WaterActor* node = self->actors.head; node; node = node->next) {
        if (node->actor == actor) {
            self->actors.Remove(node);
            delete node;
            return;
        }
    }
}

// Makes the waves of the actors and points, then animates all surfaces.
void Water__Update(CWaterMgr* self, Mtx44* view)
{
    float dt = gTime.dt;
    if (gTime.mode == Clock::kPaused) return;
    Profiler__Start(kProfileAnimatedHeightFields);
    for (WaterActor* node = self->actors.head; node; node = node->next) {
        Vec3f copy = node->actor->vel;
        Vec3f& vel = copy;
        vel.y *= 0.25f;
        float speed = Clamp(vel.Length() / node->maxSpeed, 0.0f, 1.0f);
        if (!IsNegligible(speed)) {
            float power = speed * node->power;
            for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next) WaterMesh__AddImpulseAt(mesh, &node->actor->pos, power);
        }
    }
    for (WaterPoint* point = self->points.head; point; point = point->next) {
        float speed;
        if (!point->vel) speed = 1.0f;
        else speed = Clamp(point->vel->Length() / point->maxSpeed, 0.0f, 1.0f);
        if (!IsNegligible(speed)) {
            float power = speed * point->power;
            for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next) WaterMesh__AddImpulseAt(mesh, point->pos, power);
        }
    }
    for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next) WaterMesh__Update(mesh, dt, view);
    Profiler__Stop(kProfileAnimatedHeightFields);
}

// Nearest hit of a segment with a surface; returns whether there is one. flow may be 0.
int Water__CastSegment(CWaterMgr* self, const Segment* segment, WaterHit* hit, Vec3f* flow)
{
    WaterHit found;
    Profiler__Start(kProfileAnimatedHeightFields);
    hit->mesh = 0;
    hit->t = 100000.0f;
    for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next) {
        WaterHit* f = &found;
        if (mesh->CastSegment(segment, f, flow)) {
            if (found.t < hit->t) *hit = *f;
        }
    }
    Profiler__Stop(kProfileAnimatedHeightFields);
    int any = 1;
    if (!hit->mesh) any = 0;
    return any;
}

// The same without flow; returns the number of the pool that the surface shows, -1 if nothing was hit.
int Water__CastSegmentGetPool(CWaterMgr* self, const Segment* segment, WaterHit* hit)
{
    WaterHit found;
    Profiler__Start(kProfileAnimatedHeightFields);
    hit->mesh = 0;
    hit->t = 100000.0f;
    for (WaterMesh* mesh = self->surfaces.head; mesh; mesh = mesh->next) {
        WaterHit* f = &found;
        if (mesh->CastSegment(segment, f, 0)) {
            if (found.t < hit->t) *hit = *f;
        }
    }
    Profiler__Stop(kProfileAnimatedHeightFields);
    if (hit->mesh) return hit->mesh->pool;
    return -1;
}
}
